/*************************************************
 * UV-C Sterilizer Controller
 * 4 UV-C LEDs controlled by ONE relay
 * Arduino Uno R3
 *************************************************/

// -------- PIN DEFINITIONS --------
const int relayPin  = 8;   // Relay controlling all 4 UV-C LEDs
const int startPin  = 7;   // Start button or IR sensor
const int safetyPin = 6;   // Enclosure safety switch

// -------- TIMER SETTINGS --------
const unsigned long sterilizationMinutes = 5;   // CHANGE TIME HERE
const unsigned long sterilizationTime =
  sterilizationMinutes * 60UL * 1000UL;

// -------- VARIABLES --------
bool sterilizing = false;
unsigned long cycleStartTime = 0;

void setup() {
  pinMode(relayPin, OUTPUT);
  pinMode(startPin, INPUT_PULLUP);    // Button / IR (active LOW)
  pinMode(safetyPin, INPUT_PULLUP);   // Door closed = LOW

  // Ensure UV-C LEDs are OFF at startup
  digitalWrite(relayPin, LOW);

  Serial.begin(9600);
  Serial.println("UV-C Sterilizer System Ready");
  Serial.println("4 UV-C LEDs controlled via single relay");
}

void loop() {

  // -------- SAFETY INTERLOCK --------
  if (sterilizing && digitalRead(safetyPin) == HIGH) {
    emergencyStop("Door opened");
  }

  // -------- START COMMAND --------
  if (!sterilizing && digitalRead(startPin) == LOW) {
    delay(200); // debounce
    startSterilization();
  }

  // -------- TIMER CHECK --------
  if (sterilizing) {
    if (millis() - cycleStartTime >= sterilizationTime) {
      stopSterilization();
      Serial.println("✅ Sterilization cycle completed.");
    }
  }
}

// -------- FUNCTIONS --------

void startSterilization() {
  if (digitalRead(safetyPin) == LOW) {
    sterilizing = true;
    cycleStartTime = millis();
    digitalWrite(relayPin, HIGH);   // Turn ON all 4 UV-C LEDs

    Serial.println("🔆 Sterilization started");
    Serial.print("Duration: ");
    Serial.print(sterilizationMinutes);
    Serial.println(" minutes");
  } else {
    Serial.println("❌ Cannot start: enclosure is open");
  }
}

void stopSterilization() {
  sterilizing = false;
  digitalWrite(relayPin, LOW);  // Turn OFF all UV-C LEDs
  Serial.println("🛑 Sterilization stopped");
}

void emergencyStop(String reason) {
  sterilizing = false;
  digitalWrite(relayPin, LOW);  // Immediate UV-C OFF

  Serial.print("⚠️ EMERGENCY STOP: ");
  Serial.println(reason);
}
