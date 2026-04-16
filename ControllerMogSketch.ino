#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 9 
#define SS_PIN 10
#define NR_KNOWN_KEYS 3

byte knownKeys[NR_KNOWN_KEYS][4] =  {
    {0x4D, 0xF9, 0x3C, 0x03},
    {0xE1, 0x39, 0x2B, 0x1F},
    {0x79, 0x1B, 0x48, 0x01}
};

int stateToSend = -1;

MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup()
{
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init(); 
  pinMode(3, OUTPUT); //A
  digitalWrite(3, HIGH);
  pinMode(2, OUTPUT); //B
  digitalWrite(2, HIGH);
}

void loop()
{
  while(true){
      if(stateToSend == 2){
      digitalWrite(3, LOW);
      digitalWrite(2, LOW);
      break;
    }

    if(stateToSend == 0) {
      digitalWrite(3, LOW);
      digitalWrite(2, HIGH);
      break;
    }

    if(stateToSend == 1) {
      digitalWrite(2, LOW);
      digitalWrite(3, HIGH);
      break; 
    }

    digitalWrite(3, HIGH);
    digitalWrite(2, HIGH);
    break;
  }
  

  if ( ! mfrc522.PICC_IsNewCardPresent() || ! mfrc522.PICC_ReadCardSerial() )
  {
    delay(50);
    return;
  }
    
  //remove later
  Serial.print(F("Card UID:"));
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  } 
  Serial.println("");
  //end remove


  int keyIndex = -1;
  for(int i = 0; i < NR_KNOWN_KEYS; i++){
    if(keyIndex != -1) break;
    int knownSections = 0;
    for(int j = 0; j < mfrc522.uid.size; j++){
      if(mfrc522.uid.uidByte[j] == knownKeys[i][j]){
        knownSections++;;
      }
    }

    if(knownSections >= 4) keyIndex = i;
  }

  if(keyIndex != -1)
  {
    //store which bitString to send to N64
    stateToSend = keyIndex;

    //remove later
    Serial.print("Known key found at index ");
    Serial.print(keyIndex);
    Serial.println("");
    
  }else{
    Serial.println("No known key found");
  }
  //end remove

  delay(1000);
}