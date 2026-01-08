// Pins
int pirPin = 2;
int relay = 7;  // relay connected to digital 7
int led = 13;

// Variables
int val = 0;
int relayState = 0; // 0 = off, 1 = on
unsigned long lastMotionTime = 0;
unsigned long delayTime = 15000; // 15 seconds timeout

void setup() {
  Serial.begin(9600);
  
  pinMode(pirPin, INPUT);
  pinMode(relay, OUTPUT);
  pinMode(led, OUTPUT);

  // Relay is usually Active LOW, so HIGH means OFF for most modules
  digitalWrite(relay, HIGH); 
  
  Serial.println("System started... waiting for motion");
  delay(2000); // let the sensor warm up
}

void loop() {
  val = digitalRead(pirPin);
  
  // if motion detected
  if (val == HIGH) {
    digitalWrite(relay, LOW); // Turn ON (Active Low)
    digitalWrite(led, HIGH);
    
    // update timer
    lastMotionTime = millis();
    
    if(relayState == 0){
      Serial.println("Motion detected -> Light ON");
      relayState = 1;
    }
  }
  
  // check if we should turn it off
  // if light is on AND time passed > 15 secs
  if (relayState == 1 && (millis() - lastMotionTime > delayTime)) {
    digitalWrite(relay, HIGH); // Turn OFF
    digitalWrite(led, LOW);
    
    Serial.println("No motion -> Light OFF");
    relayState = 0;
  }
  
  delay(100); // small delay for stability
}