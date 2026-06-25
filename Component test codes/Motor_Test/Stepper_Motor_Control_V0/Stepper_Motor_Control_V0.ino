// Define pin connections & motor's steps per revolution
const int dirPin1 = 2;
const int stepPin1 = 3;
const int dirPin2 = 4;
const int stepPin2 = 5;
const int dirPin3 = 6;
const int stepPin3 = 7;
const int dirPin4 = 8;
const int stepPin4 = 9;
const int dirPin5 = 10;
const int stepPin5 = 11;
const int stepsPerRevolution = 6400;

void setup() {
	// Declare pins as Outputs
	pinMode(stepPin1, OUTPUT);
	pinMode(dirPin1, OUTPUT);
	pinMode(stepPin2, OUTPUT);
	pinMode(dirPin2, OUTPUT);
	pinMode(stepPin3, OUTPUT);
	pinMode(dirPin3, OUTPUT);
	pinMode(stepPin4, OUTPUT);
	pinMode(dirPin4, OUTPUT);
	pinMode(stepPin5, OUTPUT);
	pinMode(dirPin5, OUTPUT);
}
void loop() {
	// Set motor direction clockwise
	digitalWrite(dirPin1, HIGH);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin1, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin1, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
	
	// Set motor direction counterclockwise
	digitalWrite(dirPin1, LOW);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin1, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin1, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// Set motor direction clockwise
	digitalWrite(dirPin2, HIGH);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin2, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin2, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
	
	// Set motor direction counterclockwise
	digitalWrite(dirPin2, LOW);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin2, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin2, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// Set motor direction clockwise
	digitalWrite(dirPin3, HIGH);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin3, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin3, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
	
	// Set motor direction counterclockwise
	digitalWrite(dirPin3, LOW);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin3, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin3, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// Set motor direction clockwise
	digitalWrite(dirPin4, HIGH);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin4, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin4, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
	
	// Set motor direction counterclockwise
	digitalWrite(dirPin4, LOW);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin4, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin4, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// Set motor direction clockwise
	digitalWrite(dirPin5, HIGH);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin5, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin5, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second
	
	// Set motor direction counterclockwise
	digitalWrite(dirPin5, LOW);

	// Spin motor 4 revolutions quickly
	for(int x = 0; x < 4 * stepsPerRevolution; x++)
	{
		digitalWrite(stepPin5, HIGH);
		delayMicroseconds(50);
		digitalWrite(stepPin5, LOW);
		delayMicroseconds(50);
	}
	delay(50); // Wait a second	
}