/* Fill-in information from Blynk Device Info here */
// กรอกตามของเราเลย ใน Devices --> Developers Tools (สี่เหลี่ยมค้อน ประเเจ เล็กๆ) -->  Firmwares Info (เลื่อนลงมา) 
#define BLYNK_TEMPLATE_ID "7"
#define BLYNK_TEMPLATE_NAME ""
#define BLYNK_AUTH_TOKEN ""


// นําเข้า Library ของ Blynk เเละ WiFi 
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// กําหนดขา Motor ที่ใช้ 
// เราเปลี่ยนตามที่ Hardware สอนเถอะ 
const int leftReverse  = 14; 
const int leftForward  = 27; 
const int rightForward = 26; 
const int rightReverse = 25; 
int analogPower  = 255; // ตั้งค่าเริ่มต้นไว้ที่ 255 เผื่อยังไม่ได้เลื่อน Slider V4
// const = constant = ค่าคงที่ เป็นการบอกว่าตัวเเปรนี้เป็นค่าคงที่เเละเปลี่ยนไม่ได้
// Hotspot ของเรา
char ssid[] = "";
char pass[] = "";


// This function is called every time the Virtual Pin 2 state changes
// เมื่อสถานะของปุ่ม V2 ใน Blynk เปลี่ยน (กด) จะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V2) // LEFT MO FO (ล้อซ้ายหมุนไปข้างหน้า -> รถเลี้ยวขวา)
{
    int value = param.asInt();
    if (value == 0) 
    {
        analogWrite(leftReverse, 0);
        analogWrite(leftForward, 0);
        analogWrite(rightForward, 0);
        analogWrite(rightReverse, 0);
    }
    if (value == 1)
    {
        analogWrite(leftReverse, 0);
        analogWrite(leftForward, analogPower);
        analogWrite(rightForward, 0);
        analogWrite(rightReverse, 0);
    }
}

// เมื่อสถานะของปุ่ม V1 ใน Blynk เปลี่ยน (กด) จะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V1) // RIGHT MO FO (ล้อขวาหมุนไปข้างหน้า -> รถเลี้ยวซ้าย)
{
    int value = param.asInt();
    if (value == 0)
    {
        analogWrite(leftReverse, 0);
        analogWrite(leftForward, 0);
        analogWrite(rightForward, 0);
        analogWrite(rightReverse, 0);
    }
    if (value == 1)
    {
        analogWrite(leftReverse, 0);
        analogWrite(leftForward, 0);
        analogWrite(rightForward, analogPower); // แก้จาก rightReverse เป็น rightForward
        analogWrite(rightReverse, 0);
    }
}

// เมื่อสถานะของปุ่ม V0 ใน Blynk เปลี่ยน (กด) จะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V0) // BOTH MO FO (เดินหน้าทั้ง 2 ล้อ)
{
    int value = param.asInt();
    if (value == 0)
    {
        analogWrite(leftReverse, 0);
        analogWrite(leftForward, 0);
        analogWrite(rightForward, 0);
        analogWrite(rightReverse, 0);
    }
    if (value == 1)
    {
        analogWrite(leftReverse, 0);
        analogWrite(leftForward, analogPower); 
        analogWrite(rightForward, analogPower);
        analogWrite(rightReverse, 0);
    }
}
// เมื่อสถานะของปุ่ม V3 ใน Blynk เปลี่ยน (กด) จะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V3) // BOTH MO RE (ถอยหลังทั้ง 2 ล้อ)
{
    int value = param.asInt();
    if (value == 0)
    {
        analogWrite(leftReverse, 0);
        analogWrite(leftForward, 0);
        analogWrite(rightForward, 0);
        analogWrite(rightReverse, 0);
    }
    if (value == 1)
    {
        analogWrite(leftReverse, analogPower);
        analogWrite(leftForward, 0);
        analogWrite(rightForward, 0);
        analogWrite(rightReverse, analogPower);
    }
}
// เมื่อค่าของ V4 ใน Blynk เปลี่ยนจะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V4){
    int power = param.asInt();
    // รับค่าเป็นจํานวนเต็มจาก 0-100 
    analogPower = map(power, 0, 100, 0, 255);
    // map(ตัวเเปร,min1,max1,min2,max2); 
    // คือคําสั่งที่ใช้เปลี่ยนค่าของตัวเเปรจากช่วง [min1,max1] ไปอยู่ในช่วง [min2,max2]
    // ในที่นี้คือจากกําลังมอเตอร์ 0 - 100 เปลี่ยนเป็น 0 - 255 ให้ตรงกับ Resolution ของ analogWrite();
}

// ส่วนนี้จะเป็นส่วนที่จะรันครั้งเดียวตอนทํางาน
void setup()
{
    pinMode(leftReverse, OUTPUT);
    pinMode(leftForward, OUTPUT);
    pinMode(rightForward, OUTPUT);
    pinMode(rightReverse, OUTPUT);
    // กําหนดประเภทขา โดยมอเตอร์คือ OUTPUT หรือเป็นตัวที่ esp ต้องส่งสัญญาณควบคุม
    Serial.begin(115200);
    // เริ่มการสื่อสารกับ Serial Monitor ที่ 115200 baud 
    // เปิดได้ที่ตรงเเว่นขยายด้านขวา ไว้เช็คว่ามีข้อความอะไรขึ้นไหม เหมาะกับการเเก้บัคหรือหาจุดผิดในโปรเเกรม

    WiFi.begin(ssid, pass);
    // ทําการเชื่อมต่อเข้ากับ WiFi ของเรา
    while(!WiFi.isConnected()){
        // ถ้ายังเชื่อมต่อไม่ได้ให้เเสดงผล "..." ลง Serial monitor ทุกๆ 2 วิ 
        Serial.print("...");
        delay(2000);
    }
    Serial.println("WiFi Connected!");
    // ถ้าเชื่อมต่อเสร็จสิ้นจะขึ้นข้อความข้างบนใน Serial Monitor 
    Blynk.config(BLYNK_AUTH_TOKEN); //ตั้งค่าให้ Blynk ใช้ token ของเรา
    Blynk.connect(); // เชื่อมกับ Blynk
    Serial.println("Blynk connected");
}

// ส่วนนี้จะเป็นส่วนที่จะรันตลอดตอนทํางาน
void loop()
{
    Blynk.run();
    // รัน Blynk ตลอดเวลา
}
