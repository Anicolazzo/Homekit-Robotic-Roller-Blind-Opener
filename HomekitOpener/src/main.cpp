#include <Arduino.h>
#include <HomeSpan.h>
#include <AccelStepper.h>

#define STEP_PIN   16
#define DIR_PIN    17
#define ENABLE_PIN 18

const int stepsPerRotation   = 2048 * 8;
const int NUMBER_ROTATIONS_TO_OPEN = 13;
const int totalSteps         = stepsPerRotation * NUMBER_ROTATIONS_TO_OPEN;

AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);

void enableMotor()  { digitalWrite(ENABLE_PIN, LOW); }   
void disableMotor() { digitalWrite(ENABLE_PIN, HIGH); }  

struct Blind : Service::WindowCovering {

  SpanCharacteristic *current;
  SpanCharacteristic *target;
  SpanCharacteristic *state;

  int currentSteps = 0;
  int targetSteps  = 0;
  bool moving      = false;

  Blind() : Service::WindowCovering() {
    current = new Characteristic::CurrentPosition(0);
    target  = new Characteristic::TargetPosition(0);
    state   = new Characteristic::PositionState(2); // stopped

    disableMotor();
    stepper.setCurrentPosition(0);
    stepper.setMaxSpeed(1000);      
    stepper.setAcceleration(500);   
  }

  boolean update() {
    int pct = target->getNewVal();
    targetSteps = (pct * totalSteps) / 100;

    Serial.printf("HomeKit requested: %d%% -> %d steps (currently at %d steps)\n",
                  pct, targetSteps, currentSteps);

    if (targetSteps != currentSteps) {
      enableMotor();
      stepper.moveTo(targetSteps);

      state->setVal(targetSteps > currentSteps ? 1 : 0);
      moving = true;
    }

    return true;
  }

  void poll() {
    if (!moving) return;

    stepper.run(); 

    if (!stepper.isRunning()) {
      disableMotor();
      moving = false;
      state->setVal(2);

      currentSteps = stepper.currentPosition();
      int actualPct = (currentSteps * 100) / totalSteps;
      current->setVal(actualPct);

      Serial.printf("Reached target: %d%% (%d steps)\n", actualPct, currentSteps);
    }
  }
};

Blind *myBlind;

void setup() {
  Serial.begin(115200);

  pinMode(ENABLE_PIN, OUTPUT);
  disableMotor();

  homeSpan.setPairingCode("11122333");
  homeSpan.begin(Category::WindowCoverings, "Blind Opener");

  new SpanAccessory();
    new Service::AccessoryInformation();
      new Characteristic::Identify();
    myBlind = new Blind();
}

void loop() {
  homeSpan.poll();
  myBlind->poll();
}