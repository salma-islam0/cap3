// -----------------------------------------
// Traffic Congestion Simulation
// Using same logic as your Arduino code
// -----------------------------------------

const float STABLE_THRESHOLD_CM = 3.0;
const unsigned long STABLE_TIME_MS = 5000;

unsigned long lastChangeTime = 0;
float lastDistance = 9999;
bool jamDetected = false;

unsigned long jamTime = 0;
unsigned long observationTime = 60000;   // 60 sec
unsigned long timestep = 500;            // 0.5 sec steps

// ------------- SIMULATION SETTINGS ----------------
// t_occupy changes depending on congestion
unsigned long t_occupy = 5000;  // Example: 5000 ms for medium congestion

// how often a new car arrives (in ms)
unsigned long car_interval = 10000;  // every 10 sec a car comes
// --------------------------------------------------


// ----------- Your same jam logic as checkJam() -----------
bool checkJam(float currentDist, unsigned long now) 
{
  if (currentDist >= 10.0) {
    lastDistance = currentDist;
    lastChangeTime = now;
    return false;
  }

  if (abs(currentDist - lastDistance) <= STABLE_THRESHOLD_CM) {
    if (now - lastChangeTime >= STABLE_TIME_MS) {
      return true;
    }
  } else {
    lastChangeTime = now;
  }

  lastDistance = currentDist;
  return false;
}
// ---------------------------------------------------------



void setup() {
  Serial.begin(115200);

  unsigned long now = 0;
  lastChangeTime = 0;

  while (now < observationTime) {

    // ---------------- Simulation Model ----------------
    // A car appears every car_interval ms
    // It stays in front for t_occupy ms

    unsigned long cycleTime = now % car_interval;

    float distance;

    if (cycleTime < t_occupy) {
      // Car is in front of the sensor
      distance = 5.0;  // blocked (= jam distance)
    } 
    else {
      // No car
      distance = 9999;
    }

    // -------------- Apply Arduino jam logic --------------
    bool jam = checkJam(distance, now);

    if (jam)
      jamTime += timestep;

    // -----------------------------------------------------

    now += timestep;
  }

  // --------------- Final Result ----------------
  float congestion = (float)jamTime / observationTime * 100.0;

  Serial.println("----- Simulation Result -----");
  Serial.print("t_occupy = "); Serial.print(t_occupy/1000.0); Serial.println(" sec");
  Serial.print("Jam Time = "); Serial.print(jamTime/1000.0); Serial.println(" sec");
  Serial.print("Congestion % = "); Serial.println(congestion);
}

void loop() {}
