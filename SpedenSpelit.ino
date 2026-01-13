#include <SoftwareWire.h>
#include "SpedenSpelit.h"
#include "buttons.h"
#include "display.h"
#include "leds.h"

// Use these 2 volatile variables for communicating between
// loop() function and interrupt handlers
volatile int buttonNumber = -1;
volatile bool newTimerInterrupt = false;  // timer händlääjä
const int maxButtons = 4; // Napit 0-3
const int maxSequenceLength = 100; // maxi määrä tallennettuja led lukuja
byte sequence[maxSequenceLength]; // random ledien tallentaja
int sequenceLength = 0;  // kuinka monta lediä on arvottu
int playerIndex = 0;     // index of player's current input
int correctPresses = 0;  // oikeiden painallusten määrä eli score
bool gameRunning = false;
int timerInterruptCount = 0;
float timerFrequency = 1.0;

void setup()
{
  /*
    Initialize here all modules
  */
   initializeTimer();
  initializeDisplay();  
  initButtonsAndButtonInterrupts();  
  initializeLeds();     

  sei();           

  //lcdlle viesti pelin aloituksesta
  textOnLcd("Press 4 to start");

  //alustaa random seedin
  randomSeed(analogRead(0));
}

void loop()
{

  if(buttonNumber >= 0)
  {
    int btn = buttonNumber; // copy volatile variable
    buttonNumber = -1;      // reset flag

    if(btn == 4) // Pelin aloitus nappi
    {
      if(!gameRunning)
      {
        startTheGame();
      }
    }
    else if(gameRunning && btn >= 0 && btn < maxButtons)
    {
      checkGame(btn);
    }
  }

  if(newTimerInterrupt)
  {
    newTimerInterrupt = false;

    if(gameRunning)
    {
      // Generate new random LED and add to sequence
      if(sequenceLength < maxSequenceLength)
      {
        byte newLed = random(maxButtons);  // random number between 0 and 3
        sequence[sequenceLength] = newLed;
        sequenceLength++;

        playerIndex = 0; // reset player input index

        clearAllLeds();   // turn all leds off before lighting new one
        setLed(newLed); // light the new LED
      }
    }
  }
}

void initializeTimer(void)
{
	// see requirements for the function from SpedenSpelit.h
   cli(); // Disable global interrupts during setup

  TCCR1A = 0;  // normal mode
  TCCR1B = 0;

  // Set CTC mode: WGM12 = 1
  TCCR1B |= (1 << WGM12);

  // Prescaler = 1024
  TCCR1B |= (1 << CS12) | (1 << CS10);

  OCR1A = 15624; // (16,000,000 / (1024 * 1)) - 1 = 15624

  TIMSK1 |= (1 << OCIE1A); // Enable Timer1 Compare A interrupt

  sei(); // Enable global interrupts
}
ISR(TIMER1_COMPA_vect)
{
  timerInterruptCount++;

  if(timerInterruptCount >= 10)
  {
    // nostaa interruptien nopeutta 10%:lla
    timerInterruptCount = 0;
    

    int newOCR = (int)(OCR1A * 0.9);

    OCR1A = newOCR; 
  }
  newTimerInterrupt = true;
  /*
  Communicate to loop() that it's time to make new random number.
  Increase timer interrupt rate after 10 interrupts.
  */
}


void checkGame(byte nbrOfButtonPush)
{
  if(nbrOfButtonPush == sequence[playerIndex])
  {
    playerIndex++;
    correctPresses++;

    showNumber(correctPresses); // näyttää lukeman näytöllä

    if(playerIndex >= sequenceLength)
    {
      // Player finished current sequence correctly
      // Wait for next timer interrupt to add next LED
      clearAllLeds();
    }
  }
  else
  {
    // väärän napin painalluksen jälkeen peli on ohi
    gameRunning = false;
    

    clearAllLeds();

    // lopputulos tulee näytölle näkyviin
    textOnLcd("Game Over");
    showNumber(correctPresses);

    // resetoi arvot nollaan seuraavalle pelaajalle
    sequenceLength = 0;
    playerIndex = 0;
    correctPresses = 0;

    // resetoi timersin takas 1hz:iin
    
    timerInterruptCount = 0;
    OCR1A = 15624;

    //ottaa timer interruptit pois käytöstä
    TIMSK1 &= ~(1 << OCIE1A);
  }
}


void initializeGame()
{
	{
  // nollaa kaikki arvot pelin aloittamista varten
  sequenceLength = 0;
  playerIndex = 0;
  correctPresses = 0;
  timerInterruptCount = 0;
  

  // tyhjentää ledit ja näytön peliä varten
  clearAllLeds();
  //display_clear();

  // pistää timer interruptit toimntaan
  TIMSK1 |= (1 << OCIE1A);
}
}

void startTheGame()
{
  initializeGame();
  gameRunning = true;

  // arpoo ekan ledin 
  byte firstLed = random(maxButtons);
  sequence[0] = firstLed;
  sequenceLength = 1;
  playerIndex = 0;

  clearAllLeds();
  setLed(firstLed);

  showNumber(0); //alottaa pisteeen näytöllä nollasta
}

