#include <SPI.h>
#include <SdFat.h>
#include <SFEMP3Shield.h>

#define VELOSTAT_PIN A0
#define SD_CS         9
#define EN_GPIO1      A2 
const float THRESHOLD = 3.0;

SFEMP3Shield MP3player;
SdFat sd;

// TRACKING VARIABLES
bool isPlaying = false;
bool hasStartedOnce = false; // This tells us if we need to 'Play' or 'Resume'

void setup() {
  Serial.begin(115200);
  
  pinMode(EN_GPIO1, OUTPUT);
  digitalWrite(EN_GPIO1, LOW); 

  if (!sd.begin(SD_CS, SPI_HALF_SPEED)) {
    Serial.println(F("SD Error"));
    while(1);
  }

  MP3player.begin();
  MP3player.setVolume(10, 10);
  digitalWrite(EN_GPIO1, HIGH); // Turn on amp
  
  Serial.println(F("System Ready: Pause/Resume Mode"));
}

void loop() {
  int sensorValue = analogRead(VELOSTAT_PIN);
  float voltage = sensorValue * (3.3 / 1023.0);

  if (voltage >= THRESHOLD) {
    if (!isPlaying) {
      Serial.println(F("Pressure Detected -> Play/Resume"));
      
      if (!hasStartedOnce) {
        // First time pressing the sensor: Start the file
        MP3player.playMP3("track001.mp3");
        hasStartedOnce = true; 
      } else {
        // It was already started before: Just resume
        MP3player.resumeMusic();
      }
      
      isPlaying = true;
    }
  } 
  else {
    if (isPlaying) {
      Serial.println(F("Released -> Pausing"));
      MP3player.pauseMusic();
      isPlaying = false;
    }
  }

  // OPTIONAL: If the song finishes naturally, reset hasStartedOnce
  // so the next press starts it from the beginning.
  if (hasStartedOnce && !MP3player.isPlaying() && !isPlaying) {
    hasStartedOnce = false;
    Serial.println(F("Track finished naturally. Resetting to start."));
  }

  delay(100);
}