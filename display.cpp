#include "display.h"
#include <SoftwareWire.h>
SoftwareWire Wire(7, 8);   // SDA ja SCL uudelleen määritys koska tehtävän annossa käskettiin käyttää A4 ja A5 muuhun
//lcd kirjastoja jotka tukevat SoftwareWireä
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
hd44780_I2Cexp lcd; //luodaan näyttö olio

//määritellään pinnit

int nollaus = 9;        //srclr
int siirtoKello = 10;   //srcclk
int lukitusKello = 11;  //rclk
int ulos = 12;          //oe
int sarjaTulo = 13;     //ser

//määritellään mitkä ledit minkäkin numeron kohdalla pitää sytyttää
uint8_t numerot[] = {
  0b00111111, //0
  0b00000110, //1
  0b01011011, //2
  0b01001111, //3
  0b01100110, //4
  0b01101101, //5
  0b01111101, //6
  0b00000111, //7
  0b01111111, //8
  0b01101111  //9
};

void initializeDisplay(void)
{
//määritellään pinnit outputeiksi
pinMode(nollaus, OUTPUT);
pinMode(siirtoKello, OUTPUT);
pinMode(lukitusKello, OUTPUT);
pinMode(ulos, OUTPUT);
pinMode(sarjaTulo, OUTPUT);

//määritellään lähtöarvot
digitalWrite(nollaus, HIGH);
digitalWrite(siirtoKello, LOW);
digitalWrite(lukitusKello, LOW);
digitalWrite(ulos, LOW);
digitalWrite(sarjaTulo, LOW);
Wire.begin();
lcd.begin(16, 2);
lcd.print("SPEDEN SPELIT V2.0!!");
delay(100);

//alustetaan lcd näyttö

}

void writeByte(uint8_t bits,bool last)
{
for (int i = 7; i >= 0; i--)
{
  digitalWrite(sarjaTulo, (bits >> i) & 1);
  digitalWrite(siirtoKello,HIGH);
  delay(1);
  digitalWrite(siirtoKello,LOW);
}
if (last)
{
  digitalWrite(lukitusKello,HIGH);
  delay(1);
  digitalWrite(lukitusKello,LOW);
}
}
void writeHighAndLowNumber(uint8_t kymmenet,uint8_t ykkoset)

{
  writeByte(numerot[kymmenet], false);
  writeByte(numerot[ykkoset], true);
}

void showOnSevenSegment(uint8_t numero)

{
  int kymmenet = numero / 10;
  int ykkoset = numero % 10;
  writeHighAndLowNumber(kymmenet, ykkoset);
}

void showOnLcd(uint8_t numero)
{
 
  lcd.setCursor(0,0);
  lcd.print("tulos:");
  lcd.setCursor(0,1);
  lcd.print(numero); 

}


void showNumber(uint8_t numero)
{
  showOnSevenSegment(numero);
  showOnLcd(numero);

}

void topScore(int eka, int toka, int kolmas)
{
  lcd.clear();
  lcd.setCursor(5,0);
  lcd.print("1.  ");
  lcd.print(eka);
  lcd.setCursor(1,1);
  lcd.print("2.  ");
  lcd.print(toka);
  lcd.setCursor(9,1);
  lcd.print("3.  ");
  lcd.print(kolmas);

}
void textOnLcd(String teksti)
{
  int lcdLeveys=16;
  
  int tekstiPituus = teksti.length();
  for (int i = 0; i < tekstiPituus; i++) 
  {
    lcd.setCursor(0,0);
    String nayttoTeksti = teksti.substring(i);
    if (nayttoTeksti.length() < lcdLeveys) 
    {
      nayttoTeksti += teksti.substring(0, lcdLeveys - nayttoTeksti.length());
    }
    lcd.print(nayttoTeksti);
    delay(300);
  }

}
