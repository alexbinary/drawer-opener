
#include <ArduinoBLE.h>
#include <Servo.h>


const char* deviceName = "Smart Drawers";

BLEService drawerService("B4D0A874-5F62-4E84-B641-ED066B889790");
BLEByteCharacteristic drawerCharacteristic("9ED7D01A-EB96-486D-81C0-D511A1588389", BLEWrite);
BLEByteCharacteristic servoOnValueCharacteristic("E0520155-11C3-4ED0-AE18-B95DF5BC6BFE", BLEWrite | BLERead);
BLEByteCharacteristic servoOffValueCharacteristic("D628103A-DC7A-42D2-8935-53610A7F10D2", BLEWrite | BLERead);
BLECharacteristic servoOnOffDelayCharacteristic("3CBF5A4E-E2B0-4877-8A0E-FBA9D8E1E167", BLEWrite | BLERead);

const int NUM_DRAWERS = 5;

const int connexionStatusLedPin = LED_BUILTIN;
const int servoPins[NUM_DRAWERS] = {12, 11, 10, 9, 8};

Servo servos[NUM_DRAWERS];

int servoOnValue = 120;
int servoOffValue = 90;
int servoOnOffDelay = 255;


void setup() {

  Serial.begin(9600);
  while (!Serial);

  pinMode(connexionStatusLedPin, OUTPUT);
  for (int i=0; i<NUM_DRAWERS; i++) {
    servos[i] = Servo();
    servos[i].attach(servoPins[i]);
  }

  setupBluetooth();
}


void setupBluetooth() {

  if (!BLE.begin()) {
    Serial.println("Failed to start Bluetooth module");
    while (1);
  }
  BLE.setDeviceName(deviceName);
  BLE.setLocalName(deviceName);

  drawerService.addCharacteristic(drawerCharacteristic);
  drawerService.addCharacteristic(servoOnOffDelayCharacteristic);
  drawerService.addCharacteristic(servoOnValueCharacteristic);
  drawerService.addCharacteristic(servoOffValueCharacteristic);
  BLE.addService(drawerService);

  BLE.setEventHandler(BLEConnected, bleConnected);
  BLE.setEventHandler(BLEDisconnected, bleDisconnected);
  drawerCharacteristic.setEventHandler(BLEWritten, drawerCharacteristicWritten);
  servoOnValueCharacteristic.setEventHandler(BLEWritten, servoOnValueCharacteristicWritten);
  servoOffValueCharacteristic.setEventHandler(BLEWritten, servoOffValueCharacteristicWritten);
  servoOnOffDelayCharacteristic.setEventHandler(BLEWritten, servoOnOffDelayCharacteristicWritten);

  BLE.setAdvertisedService(drawerService);
  BLE.advertise();

  Serial.println("Bluetooth active, waiting for connections...");
  Serial.print("Device name is \"");
  Serial.print(deviceName);
  Serial.println("\"");

  servoOnValueCharacteristic.writeValue(servoOnValue);
  servoOffValueCharacteristic.writeValue(servoOffValue);
  servoOnOffDelayCharacteristic.writeValue(servoOnOffDelay);
}


void loop() {

  BLE.poll();
}


void bleConnected(BLEDevice central) {

  Serial.print("Connected to central ");
  Serial.println(central.address());
  
  digitalWrite(connexionStatusLedPin, HIGH);
}


void bleDisconnected(BLEDevice central) {

  Serial.print("Disconnected from central ");
  Serial.println(central.address());
  
  digitalWrite(connexionStatusLedPin, LOW);
}


void drawerCharacteristicWritten(BLEDevice central, BLECharacteristic characteristic) {

  byte drawer = drawerCharacteristic.value();
  Serial.print("Received drawer command: ");
  Serial.println(drawer);

  openDrawer(drawer);
}


void servoOnValueCharacteristicWritten(BLEDevice central, BLECharacteristic characteristic) {

  byte onValue = servoOnValueCharacteristic.value();
  Serial.print("Updated On value: ");
  Serial.println(onValue);

  servoOnValue = onValue;
}


void servoOffValueCharacteristicWritten(BLEDevice central, BLECharacteristic characteristic) {

  byte offValue = servoOffValueCharacteristic.value();
  Serial.print("Updated Off value: ");
  Serial.println(offValue);

  servoOffValue = offValue;
}


void servoOnOffDelayCharacteristicWritten(BLEDevice central, BLECharacteristic characteristic) {

  byte delay = servoOnOffDelayCharacteristic.value();
  Serial.print("Updated On-Off delay: ");
  Serial.println(delay);

  servoOnOffDelay = delay;
}


void openDrawer(byte drawer) {

  Serial.print("Opening drawer ");
  Serial.println(drawer); 

  toggleServo(drawer-1);
}


void toggleServo(int i) {

  servos[i].write(servoOnValue);
  delay(servoOnOffDelay);
  servos[i].write(servoOffValue);
}




