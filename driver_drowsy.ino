#include <LiquidCrystal_I2C_Hangul.h>
#include <Wire.h>
#include <dht11.h>

LiquidCrystal_I2C_Hangul lcd(0x27, 16, 2); // LCD 클래스 초기화

const int Buzzer = 13;
const int IR_Obstacle = 5;
const int Analog_smoke = 34;//analog pin

dht11 DHT11;
#define DHT11PIN 4

char Data_Update[14] = "T00S00@";

const int R_Motor_Data1 = 26;
const int R_Motor_Data2 = 25;

void setup() 
{
  lcd.init();
  lcd.backlight();
  delay(500);
  lcd.clear();

  pinMode(R_Motor_Data1, OUTPUT);
  pinMode(R_Motor_Data2, OUTPUT); 
  pinMode(Buzzer, OUTPUT);
  pinMode(IR_Obstacle, INPUT);
  
  digitalWrite(Buzzer, HIGH);
  delay(1000);
  digitalWrite(Buzzer, LOW);
  delay(500);

  digitalWrite(R_Motor_Data1,HIGH);
  digitalWrite(R_Motor_Data2,LOW);
  delay(500);
  digitalWrite(R_Motor_Data1,LOW);
  digitalWrite(R_Motor_Data2,HIGH);
  delay(500);

  Serial.begin(9600);
  delay(500);
}

void loop() 
{
   digitalWrite(R_Motor_Data1,HIGH);
  digitalWrite(R_Motor_Data2,LOW);
  delay(500);
  
    int chk = DHT11.read(DHT11PIN);

   
  if(digitalRead(IR_Obstacle )==LOW)
  {
      digitalWrite(R_Motor_Data1,LOW);
      digitalWrite(R_Motor_Data2,LOW);
      delay(500);
  }
 
 Serial.println((float)DHT11.temperature, 2);

  int Temperature_Value = (float)DHT11.temperature;
  int Temperature_Value_Temp = Temperature_Value;
  Data_Update[2] = (Temperature_Value % 10) + 48;
  Temperature_Value = Temperature_Value / 10;
  Data_Update[1] = (Temperature_Value % 10) + 48;
  
 if(Temperature_Value_Temp > 35)
 {
  lcd.setCursor(1,1);
   lcd.print("High temp");
 }
  

  int sensor_value = analogRead(Analog_smoke);  // Read the analog input value
  float voltage = sensor_value * (5.0 / 1023.0)*100;  // Convert the analog value to voltage
    int voltage_smoke =((float)voltage);
    
    int voltage_smoke_Temp =voltage_smoke ;
    Data_Update[5] = (voltage_smoke % 10) + 48;
    voltage_smoke = voltage_smoke / 10;
    Data_Update[4] = (voltage_smoke % 10) + 48;
     Serial.println(voltage_smoke);

     if(voltage_smoke>=50  )
     {
      
      lcd.setCursor(1,1);
      lcd.print("High Smoke");
      delay(1000);
     
     }
     

     delay(1000);
      lcd.clear();
      lcd.print(Data_Update);
      Serial.println(Data_Update);
      lcd.setCursor(0,0);
      lcd.print(Data_Update);
      delay(2000);  

 
}
