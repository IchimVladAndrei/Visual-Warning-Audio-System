#define BUFFER_SIZE 10

const int MIC = A0;
const int RED_LED = 13;
const int YELLOW_LED = 12;
const int GREEN_LED = 11;

const int DANGER_THRESHOLD = 300;
const int WARN_THRESHOLD = 150;

unsigned long dangerStart = 0;
const unsigned long DANGER_DURATION = 4000;
unsigned long warnStart = 0;
const unsigned long WARN_DURATION = 2000;

bool redLedState = false;
unsigned long lastBlinkTime = 0;
const unsigned long BLINK_INTERVAL = 500;

int amplitudeBuffer[BUFFER_SIZE];
int index = 0;

String currentStatus = "SAFE";
unsigned long lastStatusChange = 0;

/**
 * blinkRedLed
 *
 * Toggles the RED_LED on and off at BLINK_INTERVAL, using timer based on millis().
 */
void blinkRedLed()
{
    unsigned long currentTime = millis();
    if (currentTime - lastBlinkTime >= BLINK_INTERVAL)
    {
        redLedState = !redLedState;
        digitalWrite(RED_LED, redLedState);
        lastBlinkTime = currentTime;
    }
}
/**
 * getAmplitude
 *
 * Measures the peak-to-peak amplitude of the analog signal on A0
 * over a sampling interval (default: 50ms).
 *
 * \@param time Sampling duration in milliseconds
 * \@return Peak-to-peak amplitude (max - min analog reading)
 */
int getAmplitude(int time = 50)
{
    unsigned long startTime = millis();
    int maxVal = 0;
    int minVal = 1023;

    while (millis() - startTime < time)
    {
        int sample = analogRead(A0);
        if (sample > maxVal)
            maxVal = sample;
        if (sample < minVal)
            minVal = sample;
    }

    return maxVal - minVal;
}
/**
 * getSmoothedAmplitude
 * 
 * Applies a moving average over the last BUFFER_SIZE amplitude readings,
 * collected using getAmplitude(), to reduce spikes and short-term noise.
 *
 * \@param time sampling duration for each amplitude reading (default: 50ms)
 * \@return averaged amplitude value
 */
int getSmoothedAmplitude(int time = 50)
{
    int amplitude = getAmplitude(time);
    amplitudeBuffer[index] = amplitude;
    index = (index + 1) % BUFFER_SIZE;

    long sum = 0;
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        sum += amplitudeBuffer[i];
    }
    return sum / BUFFER_SIZE;
}
/**
 * logStatus
 * ---------
 * Logs a status transition by printing the current time, previous status,
 * and how long that status lasted. Updates the current status and timestamp.
 *
 * format: <millis>,<status>,<duration>
 *
 * \@param newStatus The new status being entered (OK/WARNING/DANGER)
 */
void logStatus(String newStatus)
{

    unsigned long now = millis();
    unsigned long duration = now - lastStatusChange;

    Serial.print(now);
    Serial.print(",");
    Serial.print(currentStatus);
    Serial.print(",");
    Serial.println(duration);

    currentStatus = newStatus;
    lastStatusChange = now;
}

void setup()
{
    pinMode(RED_LED, OUTPUT);
    pinMode(YELLOW_LED, OUTPUT);
    pinMode(GREEN_LED, OUTPUT);
    Serial.begin(9600);
}

void loop()
{

    // int senzorReading = getAmplitude();
    // int senzorReading=analogRead(MIC);

    int senzorReading = getSmoothedAmplitude();

    // Serial.println(senzorReading);

    unsigned long now = millis();
    String newStatus = "SAFE";
    if (senzorReading >= DANGER_THRESHOLD)
    {
        if (dangerStart == 0)
        {
            dangerStart = now;
        }
        if (now - dangerStart >= DANGER_DURATION)
        {
            blinkRedLed();
            newStatus = "DANGER";
            digitalWrite(YELLOW_LED, LOW);
            digitalWrite(GREEN_LED, LOW);
        }
        else
        {
            digitalWrite(RED_LED, LOW);
            redLedState = false;
        }
        warnStart = 0;
    }
    else if (senzorReading >= WARN_THRESHOLD && senzorReading <= DANGER_THRESHOLD)
    {
        digitalWrite(RED_LED, LOW);
        redLedState = false;

        if (warnStart == 0)
        {
            warnStart = now;
        }
        if (now - warnStart >= WARN_DURATION)
        {
            newStatus = "WARNING";
            digitalWrite(GREEN_LED, LOW);
            digitalWrite(YELLOW_LED, HIGH); // ensure to reset
        }
        else
        {
            digitalWrite(YELLOW_LED, LOW);
        }

        dangerStart = 0;
    }
    else
    {

        digitalWrite(RED_LED, LOW);
        digitalWrite(YELLOW_LED, LOW);
        newStatus = "SAFE";
        dangerStart = 0;
        redLedState = false;
        warnStart = 0;

        digitalWrite(GREEN_LED, HIGH);
    }
    if (newStatus != currentStatus)
    {
        logStatus(newStatus);
    }
}