#include<LiquidCrystal_I2C_Hangul.h>
#include<Wire.h>
#include <dht11.h>

LiquidCrystal_I2C_Hangul lcd(0x27,16,2);//LCD 클래스 초기화

const int Buzzer = 13;
const int IR_Obstacle = 5;
const int smoke_sensor = 34;// A0 

dht11 DHT11;
#define  DHT11PIN 4

const int L_Motor_Data1 = 14;
const int L_Motor_Data2 = 27;
const int R_Motor_Data1 = 26;
const int R_Motor_Data2 = 25;

void setup() {
//LCD code 
 
  lcd.init();
  lcd.backlight();
  delay(500);
  lcd.clear();

}
  pinMode(L_Motor_Data1, OUTPUT);
  pinMode(L_Motor_Data2, OUTPUT);
  pinMode(R_Motor_Data1, OUTPUT);
  pinMode(R_Motor_Data2, OUTPUT);
  
 
//IR sensor
  delay(500);
  pinMode(Buzzer, OUTPUT);
  pinMode(IR_Obstacle, INPUT);
  
  digitalWrite(Buzzer, HIGH);
  delay(1000);
  digitalWrite(Buzzer, LOW);
  delay(500);
 
  delay(500);
  Serial.begin(9600);  
  delay(500);

}

void loop() 
{
   lcd.setCursor(0,0);
  lcd.print("");
  lcd.setCursor(0,1);
  lcd.print(" Vehicle hear me  ");
  delay(1000);
  lcd.clear();


{
//IR sensor
   delay(500);
  if(digitalRead(IR_Obstacle) == LOW)
  {
    digitalWrite(Buzzer, HIGH);
    delay(2000);
  }
    else{
    digitalWrite(Buzzer, LOW);
    delay(500);
  } 
  } 
//dht code
  int chk = DHT11.read(DHT11PIN);

  Serial.print("Humidity (%): ");
  Serial.println((float)DHT11.humidity, 2);

  Serial.print("Temperature (C): ");
  Serial.println((float)DHT11.temperature, 3);

  delay(5000);
  }
//smoke sensor
  // put your main code here, to run repeatedly:

  int Smoke = analogRead(smoke_sensor);    
  int Smoke_Temp = ((1024.0/ Smoke)*5000 ) / 10;  
//  unsigned int Smoke_Temp = ( Smoke/1024.0 ) * 500;  
  //unsigned int Smoke_Temp = ((Smoke * 5.0) /1023.0 ) * 100;  
//  Smoke_Temp = 500 - Smoke_Temp;
  Serial.print( "S" );
  Serial.println( Smoke_Temp );
  delay(2000);
  }

      digitalWrite(L_Motor_Data1, HIGH);
      digitalWrite(L_Motor_Data2, LOW);
      digitalWrite(R_Motor_Data1, HIGH);
      digitalWrite(R_Motor_Data2, LOW);
      delay(1000);
      digitalWrite(L_Motor_Data1, HIGH);
      digitalWrite(R_Motor_Data1, HIGH);
      delay(500);

      
      digitalWrite(L_Motor_Data1, LOW);
      digitalWrite(L_Motor_Data2, HIGH);
      digitalWrite(R_Motor_Data1, LOW);
      digitalWrite(R_Motor_Data2, HIGH);
      delay(1000);
      digitalWrite(L_Motor_Data2, LOW);
      digitalWrite(R_Motor_Data2, LOW);
      delay(500);

      digitalWrite(L_Motor_Data1, LOW);
      digitalWrite(L_Motor_Data2, HIGH);
      digitalWrite(R_Motor_Data1, HIGH);
      digitalWrite(R_Motor_Data2, LOW);
      delay(1000);
      digitalWrite(L_Motor_Data2, LOW);
      digitalWrite(R_Motor_Data1, LOW);
      delay(500);

      
      digitalWrite(L_Motor_Data1, HIGH);
      digitalWrite(L_Motor_Data2, LOW);
      digitalWrite(R_Motor_Data1, LOW);
      digitalWrite(R_Motor_Data2, HIGH);
      delay(1000);
      digitalWrite(L_Motor_Data1, LOW);
      digitalWrite(R_Motor_Data2, LOW);
      delay(500);

  
}
