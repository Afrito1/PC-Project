

// ----- SETUP -----

// Libraries
#include <Wire.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <Adafruit_NeoPixel.h>

// Definitions
#define PIN_8 8
#define PIN_9 9
#define PIN_10 10
#define PIN_11 11
#define PIN_12 12
#define PIN_13 13

#define NUMPIXELS 1 

// Setup Neopizels
Adafruit_NeoPixel strip8(NUMPIXELS, PIN_8, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip9(NUMPIXELS, PIN_9, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip10(NUMPIXELS, PIN_10, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip11(NUMPIXELS, PIN_11, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip12(NUMPIXELS, PIN_12, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip13(NUMPIXELS, PIN_13, NEO_GRB + NEO_KHZ800);



// Colours
uint32_t OFF = strip8.Color(0, 0, 0);
uint32_t GREEN  = strip8.Color(0, 255, 0);
uint32_t RED    = strip8.Color(255, 0, 0);
uint32_t BLUE   = strip8.Color(0, 0, 255);
uint32_t YELLOW = strip8.Color(255, 150, 0);
uint32_t ORANGE = strip8.Color(255, 79, 0);
uint32_t PINK = strip8.Color(255,20,147);

// Setup MPU
const int MPU = 0x68;

// Accelerometer readings
int16_t AcX, AcY, AcZ;

// Thresholds
const int POS_THRESHOLD = 14000;
const int NEG_THRESHOLD = -14000;

// Speaker
SoftwareSerial mySerial(2, 3); // TX, RX
DFRobotDFPlayerMini myDFPlayer;

// Face Class 
class Face{
  private:
    uint32_t color;
    Adafruit_NeoPixel* LED;
  
  public:
    Face() {
      color = 0;
      LED = nullptr;
    }

    Face(Adafruit_NeoPixel* p){
      LED = p;
      color = BLUE;
      turnOff();
    }

    // Methods
    uint32_t getColor() { return color; }

    void printColor(){
      if(getColor() == GREEN){Serial.println("Green");}
      if(getColor() == BLUE){Serial.println("Blue");}
      if(getColor() == YELLOW){Serial.println("Yellow");}
      if(getColor() == RED){Serial.println("Red");}
      if(getColor() == PINK){Serial.println("Pink");}
      if(getColor() == ORANGE){Serial.println("Orange");}
      return;
    }

    bool isBaseFace(){
      
    }

    bool isOn(){
      if(LED->getPixelColor(0) == OFF){return false;}
      return true;
    }

    void changeColor(uint32_t colorCode){
      color = colorCode;
      LED->setPixelColor(0, colorCode);
    }

    void turnOff(){
      LED->setPixelColor(0, OFF);
      LED->show();
    }

    void turnOn(){
      LED->setPixelColor(0, color);
      LED->show();
    }

    void toggle(){
      if(isOn()){turnOff();}
      else{turnOn();}
    }
};

// Game state
Face* targetFace;
Face* currentFace;
Face* topFace;
bool GameOver;
int SimonSays, Countdown, RoundTime = 0;
String loseMessage = "Simon didn't say that";
uint32_t colorAssign[6] = {BLUE, RED, GREEN, YELLOW, PINK, ORANGE};
Face faces[6];
int winCountdown = 2000;

// Wire Setup
void setup() {
  mySerial.begin(9600);
  Serial.begin(9600);
  Wire.begin();
  strip8.begin();
  strip9.begin();
  strip10.begin();
  strip11.begin();
  strip12.begin();
  strip13.begin();
  
    // --- Set brightness for ALL NeoPixel strips ---
  uint8_t brightness = 128;  // 50%
  strip8.setBrightness(brightness);
  strip9.setBrightness(brightness);
  strip10.setBrightness(brightness);
  strip11.setBrightness(brightness);
  strip12.setBrightness(brightness);
  strip13.setBrightness(brightness);

  // Wake up MPU
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  delay(100);
  randomSeed(analogRead(0));

  // DF Player
  if (!myDFPlayer.begin(mySerial)) {
    while(true); // Stop here if init fails
    Serial.println("waiting");
  }
  Serial.println("DFPlayer Mini online.");
  myDFPlayer.volume(15);   // Volume (0-30)

  // --- COLOURS ---
  // myDFPlayer.playFolder(0, 0); //Yellow
  // delay(2000);
  // myDFPlayer.playFolder(0, 1); //Red
  // delay(2000);
  // myDFPlayer.playFolder(0, 2); //Green
  // delay(2000);
  // myDFPlayer.playFolder(0, 3); //Blue
  // delay(2000);
  // myDFPlayer.playFolder(0, 4); //Pink
  // delay(2000);
  // myDFPlayer.playFolder(0, 5); //Orange
  // delay(2000);

  // --- SIMON SAYS ---
  // myDFPlayer.playFolder(1, 1); //Simon Says
  // delay(2000);
  // myDFPlayer.playFolder(1, 2); //Simon Didn't Say That
  // delay(2000);
  // myDFPlayer.playFolder(1, 3); //Welcome. Turn to blue
  // delay(6000);
  // myDFPlayer.playFolder(1, 4); //Oh no too Slow
  // delay(2000);
  // myDFPlayer.playFolder(1, 5); //Let's go faster
  // delay(2000);
  

  // --- SFX ---

  // myDFPlayer.playFolder(2, 0); //Correct
  // delay(2000);
  
  // myDFPlayer.playFolder(2, 1); //Incorrect
  // delay(2000);



// Faces Setup
  faces[0] = Face(&strip8); // BASE FACE
  faces[1] = Face(&strip9);
  faces[2] = Face(&strip10);
  faces[3] = Face(&strip11);
  faces[4] = Face(&strip12);
  faces[5] = Face(&strip13);
  // checkSides();
  setUpGame();
}

void checkSides(){
  faces[5].turnOn();
  Serial.println("TOP");
  delay(4000);
  faces[4].turnOn();
  Serial.println("BOTTOM");
  delay(4000);
  faces[2].turnOn();
  Serial.println("RIGHT");
  delay(4000);
  faces[0].turnOn();
  Serial.println("LEFT");
  delay(4000);
  faces[3].turnOn();
  Serial.println("FRONT");
  delay(4000);
  faces[1].turnOn();
  Serial.println("BACK");
  delay(4000);

}

void welcome(){
  Serial.println("Welcome mode started.");
  faces[5].changeColor(BLUE);

    Face* blueFace = &faces[5];   // The face the player must orient up
    uint32_t flashColor = BLUE;
    bool flashState = false;

    // Play your audio
    myDFPlayer.playFolder(1, 3);
    // "Welcome, to begin, turn the blue face of the cube upwards"

    unsigned long lastFlash = millis();

    for(int i=0; i<10; i++){
      blueFace->turnOn();
      delay(300);
      blueFace->turnOff();
      delay(300);
    }

    while (true) {

        // --- Flash the blue face ---
        if (millis() - lastFlash > 300) {   // toggle every 300ms
            if (flashState) {
                blueFace->turnOff();
            } else {
                blueFace->changeColor(flashColor);
                blueFace->turnOn();
            }
            flashState = !flashState;
            lastFlash = millis();
        }

        // --- Check if cube is correctly oriented ---
        Face* stable = getStableFaceNonBlocking(); 

        if (stable == blueFace) {
            Serial.println("Player oriented the cube correctly!");
            blueFace->turnOn();   // solid ON to confirm
            delay(500);
            break;                // exit welcome mode
        }
    }


}

void turnOnAll(){
  for (int i = 0; i < 6; i++) {
    faces[i].turnOn();
  }
}
void turnOffAll(){
  for (int i = 0; i < 6; i++) {
    faces[i].turnOff();
  }
}
void toggleAll(){
  for (int i = 0; i < 6; i++) {
    faces[i].toggle();
  }
}

void loop() {
  Serial.println("New round");
  delay(10);

  startRound();
  delay(10);
  
  
  
  // SIMON DIDN'T SAY
  if(SimonSays == 0){
    Serial.println("Player shouldn't move!");
    topFace = getStableTopFace();

    int movedCount = 0;

while (Countdown > 0) {

    Face* f = detectFace();

    if (f != topFace && f != nullptr) {
        movedCount++;
    } else {
        movedCount = 0;  // reset if reading matches again
    }

    // Require at least 3 stable readings before GameOver
    if (movedCount >= 3) {  
        GameOver = true;
        break;
    }

    Countdown--;
    delay(10);
    Serial.println(Countdown);
}
  }

  if(SimonSays > 0){
    Serial.println("Simon said the colour — player must end on targetFace!");

    // Count down without judging movement
    while (Countdown > 0) {
        delay(10);
        Countdown--;
    }

    // After countdown: get a stable reading
    Face* finalFace = getStableTopFace();

    // Final judgement
    if (finalFace == targetFace) {
        Serial.println("Success! Player ended on the correct face.");
        GameOver = false;
    } else {
        Serial.println("Fail — player ended on the wrong face.");
        GameOver = true;
    }
  }

  if(GameOver){
    gameOver();
  }
  else{
     myDFPlayer.playFolder(2, 0); //Correct
  delay(2000);
  }

}

void gameOver(){
  myDFPlayer.stop();
  delay(50);
  myDFPlayer.playFolder(2, 1);
  turnOffAll();
  delay(500);
  turnOnAll();
  delay(500);
  turnOffAll();
  delay(500);
  turnOnAll();
  myDFPlayer.stop();
  if(loseMessage == "too slow"){myDFPlayer.playFolder(1, 4);}
  else{myDFPlayer.playFolder(1, 2);}
  delay(500);
  turnOffAll();
  delay(500);
  turnOnAll();
  delay(500);
  turnOffAll();
  delay(500);
  turnOnAll();
  delay(500);
  turnOffAll();
  myDFPlayer.stop();
  myDFPlayer.reset();
  delay(1500);
  myDFPlayer.volume(10);
  delay(1500);
  
  

  setUpGame();
}

bool isAtNeutral(){
  if(detectFace() == &faces[4]){
    
    
    return true;
  }

  return false;
}

// --- Read accelerometer
void readAccel() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6, true);

  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();
}

// --- Detect which face is up
Face* detectFace() {
  readAccel();

  int absX = abs(AcX);
  int absY = abs(AcY);
  int absZ = abs(AcZ);

  // X-axis dominates
  if (absX > absY && absX > absZ) {
    if (AcX > POS_THRESHOLD) {Serial.print("facing right "); faces[2].printColor();return &faces[2];}  // +X
    if (AcX < NEG_THRESHOLD) {Serial.print("facing left "); faces[0].printColor();return &faces[0];}  // -X
  }

  // Y-axis dominates
  if (absY > absX && absY > absZ) {
    if (AcY > POS_THRESHOLD) {Serial.print("facing back "); faces[1].printColor();return &faces[1];}  // +Y
    if (AcY < NEG_THRESHOLD) {Serial.print("facing front "); faces[3].printColor();return &faces[3];}  // -Y
  }

  // Z-axis dominates
  if (absZ > absX && absZ > absY) {
    if (AcZ > POS_THRESHOLD) {Serial.print("facing top "); faces[5].printColor();return &faces[5];}  // +Z (top)
    if (AcZ < NEG_THRESHOLD) {Serial.print("facing Bottom "); faces[4].printColor();return &faces[4];}  // -Z (bottom)
  }

  return nullptr; // NEUTRAL / in-between
}

Face* getStableFaceNonBlocking() {
    static Face* last = nullptr;
    static int count = 0;

    Face* f = detectFace();

    if (f == last && f != nullptr) {
        count++;
    } else {
        count = 0;
    }

    last = f;

    if (count >= 5) {
        return f;   // stable face found
    }

    return nullptr; // still unstable
}

Face* getStableTopFace() {
    Face* stable = nullptr;
    Face* last = nullptr;
    int count = 0;

    while (count < 4) {
        Face* f = detectFace();

        if (f == last && f != nullptr) {
            count++;
        } else {
            count = 0;
        }

        last = f;
        delay(10); // debounce
    }

    return last;  // this is the stable, confirmed top face
}

// --- Pick a random color
Face* pickTargetFace() {
    // --- Wait for stable top face ---
    Face* stable = nullptr;
    Face* last = nullptr;
    int count = 0;

    while (count < 4) {          // require 4 identical readings
        Face* f = detectFace();

        if (f == last && f != nullptr) {
            count++;
        } else {
            count = 0;
        }

        last = f;
        delay(10);               // small debounce, prevents spamming
    }

    stable = last;               // this is the stable top face
    

    // --- Pick a different face ---
    int i;
    do {
        i = random(6);
    } while (&faces[i] == stable);

    return &faces[i];
}





void sayTargetColor(){
  if(targetFace->getColor() == GREEN){
        Serial.println("GREEN!");
        myDFPlayer.playFolder(0, 2); //Green
        
        // delay(2000);
      }
  if(targetFace->getColor() == BLUE){
    Serial.println("BLUE!");
    myDFPlayer.playFolder(0, 3); //Green
    
    // delay(2000);
  }
  if(targetFace->getColor() == YELLOW){
    Serial.println("YELLOW!");
    myDFPlayer.playFolder(0, 0); //Green
    
    // delay(2000);
  }
  if(targetFace->getColor() == RED){
    Serial.println("RED!");
    myDFPlayer.playFolder(0, 1); //Green
    
    // delay(2000);
  }
  if(targetFace->getColor() == PINK){
    Serial.println("PINK!!");
    myDFPlayer.playFolder(0, 4); //Pink
    
    // delay(2000);
  }
  if(targetFace->getColor() == ORANGE){
    Serial.println("ORANGE!");
    myDFPlayer.playFolder(0, 5); //Pink
    
    // delay(2000);
  }
  

}

void setUpGame(){
targetFace = nullptr;
RoundTime = 400;
welcome();
}

void shuffleColors() {
  for (int i = 5; i > 0; i--) {
    int j = random(0, i + 1);  // random index from 0 to i
    uint32_t temp = colorAssign[i];
    colorAssign[i] = colorAssign[j];
    colorAssign[j] = temp;
  }
}

void assignColors() {
  shuffleColors(); // randomize colors

  for (int i = 0; i < 6; i++) {
    faces[i].changeColor(colorAssign[i]); // assign a unique color
  }
}

void startRound(){
  
  
  turnOffAll();
  GameOver = false;
  Countdown = RoundTime;
  loseMessage = "Simon didn't say that";
  assignColors();
  targetFace = pickTargetFace();
  Serial.println("chosen face");

  
  
  
  SimonSays = random(3);
  

  


  
  if(SimonSays > 0 ){
    int winCountdown = 2000;
    myDFPlayer.stop();
    delay(50);
    myDFPlayer.playFolder(1, 1);  // Simon Says
    delay(1800);
    myDFPlayer.stop();
    delay(100);
    sayTargetColor();
    delay(1000);
  }

  if(SimonSays == 0){
    myDFPlayer.stop();
    delay(50);
    sayTargetColor();
    delay(1000);
    
  }
  
  turnOnAll();
  delay(500);
  myDFPlayer.stop();
}
