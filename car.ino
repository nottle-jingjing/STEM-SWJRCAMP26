/* Fill-in information from Blynk Device Info here */
// กรอกตามของเราเลย ใน Devices --> Developers Tools (สี่เหลี่ยมค้อน ประเเจ เล็กๆ) -->  Firmwares Info (เลื่อนลงมา) 
// TO DO 1 กรอกข้อมูลจาก Blynk
#define BLYNK_TEMPLATE_ID ""
#define BLYNK_TEMPLATE_NAME ""
#define BLYNK_AUTH_TOKEN ""


// นําเข้า Library ของ Blynk เเละ WiFi 
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// กําหนดขา Motor ที่ใช้ 
// เราเปลี่ยนตามที่ Hardware สอนเถอะ 
// กําหนดขา Motor ที่ใช้ 
// เราเปลี่ยนตามที่ Hardware สอนเถอะ  ปล. อาจจะต้องเปลี่ยน pin ถ้ามอเตอร์หมุนไม่ตรง
const int rightForward = 19; //IN1
const int rightReverse = 18; //IN2
const int leftForward  = 27; //IN3
const int leftReverse  = 14; //IN4 
// IN1 IN2 IN3 IN4 คือ pin ที่กําหนดทิศทางในการจ่ายไฟของ L298 ซึ่งคือตัวเเปร 4 ตัวด้านบน :D
const int EN_left = 32; // ENA เเละ ENB ใน L298 มีหน้าที่เป็นตัวรับสัญญาณ PWM กําลังมอเตอร์เพื่อควบคุมตามที่เราปรับ
const int EN_right = 33;
// const = constant = ค่าคงที่ เป็นการบอกว่าตัวเเปรนี้เป็นค่าคงที่เเละเปลี่ยนไม่ได้
//กําลังมอเตอร์ฝั่งซ้าย (0-255)
int analogPowerLeft  = 255; // ตั้งค่าเริ่มต้นไว้ที่ 255 เผื่อยังไม่ได้เลื่อน Slider V4 
//กําลังมอเตอร์ฝั่งขวา
int analogPowerRight  = 255; // ตั้งค่าเริ่มต้นไว้ที่ 255 เผื่อยังไม่ได้เลื่อน Slider V5



// Hotspot ของเรา
//TO DO 1 เลือกฮอตสปอทใครก็ได้ในกลุ่มเรามา 1 คน:
//อย่าลืม !! เปิด 2.4 GHz ให้ด้วย 
char ssid[] = "";
char pass[] = "";

// เมื่อสถานะของปุ่ม V0 ใน Blynk เปลี่ยน (กด) จะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V0) // BOTH MO FO (เดินหน้าทั้ง 2 ล้อ)
{
    int value = param.asInt();
    if (value == 0)
    {
        digitalWrite(leftReverse, 0);
        digitalWrite(leftForward, 0);
        digitalWrite(rightForward, 0);
        digitalWrite(rightReverse, 0);
        analogWrite(EN_right, 0);
        analogWrite(EN_left, 0);
    }
    if (value == 1)
    {
        digitalWrite(leftReverse, 0);
        digitalWrite(leftForward, 1); 
        digitalWrite(rightForward, 1);
        digitalWrite(rightReverse, 0);
        analogWrite(EN_right,analogPowerRight);
        analogWrite(EN_left,analogPowerLeft);
        // จ่ายสัญญาณ digital ไปที่ขา rightForward,leftForward เพื่อให้ล้อเดินหน้า
        // จ่ายสัญญาณ analog ด้วยกําลังที่ต้องการเพื่อควบคุมล้อทั้งสองฝั่ง
    }
}

// เมื่อสถานะของปุ่ม V1 ใน Blynk เปลี่ยน (กด) จะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V1) // RIGHT MO FO (ล้อขวาหมุนไปข้างหน้า -> รถเลี้ยวซ้าย)
{
    int value = param.asInt();
    if (value == 0)
    {
        digitalWrite(leftReverse, 0);
        digitalWrite(leftForward, 0);
        digitalWrite(rightForward, 0);
        digitalWrite(rightReverse, 0);
        analogWrite(EN_right, 0);
        analogWrite(EN_left, 0);
        //หยุดรถ
    }
    if (value == 1)
    {
        digitalWrite(leftReverse, 0);
        digitalWrite(leftForward, 0);
        digitalWrite(rightForward, 1); 
        digitalWrite(rightReverse, 0);
        analogWrite(EN_right,analogPowerRight);
        analogWrite(EN_left,0);
        // จ่ายสัญญาณ digital ไปที่ขา rightForward เพื่อให้ล้อฝั่งขวาเดิน
        // จ่ายสัญญาณ analog ด้วยกําลังที่ต้องการเพื่อควบคุมล้อฝั่งขวา
    }
}

// This function is called every time the Virtual Pin 2 state changes
// เมื่อสถานะของปุ่ม V2 ใน Blynk เปลี่ยน (กด) จะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V2) // LEFT MO FO (ล้อซ้ายหมุนไปข้างหน้า -> รถเลี้ยวขวา)
{
    //TO DO 2:
    // สั้งจ่ายไฟให้ล้อซ้ายเดินหน้าเพื่อให้รถเลี้ยวขวา (*เมื่อกดปุ่ม*)
    // ** จ่ายสัญญาณ digital เพื่อควบคุมทิศทาง
    // ** จ่ายสัญญาณ analog เพื่อควบคุมความเร็ว 
}


// เมื่อสถานะของปุ่ม V3 ใน Blynk เปลี่ยน (กด) จะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V3) // BOTH MO RE (ถอยหลังทั้ง 2 ล้อ)
{
    //TO DO 3:
    //  สั้งจ่ายไฟให้ล้อทั้งสองถอยหลังเพื่อให้รถถอยหลัง (**เมื่อกดปุ่ม**)
    // ** จ่ายสัญญาณ digital เพื่อควบคุมทิศทาง
    // ** จ่ายสัญญาณ analog เพื่อควบคุมความเร็ว 
}

// เมื่อค่าของ V4 ใน Blynk เปลี่ยนจะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V4){
    //ฝั่งซ้าย
    // **กําลังที่ปรับจะนําไปใช้ก็ค่อเมื่อมอเตอร์หยุดเเล้วเท่านั้น**
    // เพราะไม่ได้เช็คว่ามอเตอร์ติดอยู่ไหม ถ้ามอเคอร์ติดอยู่จะใช้ power ค่าก่อนหน้า
    int powerLeft = param.asInt();
    // รับค่าเป็นจํานวนเต็มจาก 0-100 
    analogPowerLeft = map(powerLeft, 0, 100, 0, 255);
    // map(ตัวเเปร,min1,max1,min2,max2); 
    // คือคําสั่งที่ใช้เปลี่ยนค่าของตัวเเปรจากช่วง [min1,max1] ไปอยู่ในช่วง [min2,max2]
    // ในที่นี้คือจากกําลังมอเตอร์ 0 - 100 เปลี่ยนเป็น 0 - 255 ให้ตรงกับ Resolution ของ analogWrite();
}

// เมื่อค่าของ V5 ใน Blynk เปลี่ยนจะทํางานตามโค้ดข้างใน 
BLYNK_WRITE(V5){
    //ฝั่งขวา
    // **กําลังที่ปรับจะนําไปใช้ก็ค่อเมื่อมอเตอร์หยุดเเล้วเท่านั้น**
    // เพราะไม่ได้เช็คว่ามอเตอร์ติดอยู่ไหม ถ้ามอเคอร์ติดอยู่จะใช้ power ค่าก่อนหน้า
    int powerRight = param.asInt();
    // รับค่าเป็นจํานวนเต็มจาก 0-100 
    analogPowerRight = map(powerRight, 0, 100, 0, 255);
    // map(ตัวเเปร,min1,max1,min2,max2); 
    // คือคําสั่งที่ใช้เปลี่ยนค่าของตัวเเปรจากช่วง [min1,max1] ไปอยู่ในช่วง [min2,max2]
    // ในที่นี้คือจากกําลังมอเตอร์ 0 - 100 เปลี่ยนเป็น 0 - 255 ให้ตรงกับ Resolution ของ analogWrite();
}

// ส่วนนี้จะเป็นส่วนที่จะรันครั้งเดียวตอนทํางาน
void setup()
{
    //TO DO 4:
    // เริ่มการสื่อสารกับ Serial Monitor ที่ 115200 baud
    // เปิดได้ที่ตรงเเว่นขยายด้านขวา ไว้เช็คว่ามีข้อความอะไรขึ้นไหม เหมาะกับการเเก้บัคหรือหาจุดผิดในโปรเเกรม

    //TO DO 5:
    // กําหนดประเภทขา leftReverse leftForward rightReverse rightForward EN_left EN_right 
    // ให้เป็น OUTPUT หรือเป็นตัวที่ esp ต้องส่งสัญญาณควบคุม  ให้หมด 

    WiFi.mode(WIFI_STA); //ตั้งใช้เชื่อมกับ Hotspot ที่่เคยเชื่อม
    delay(500);
    WiFi.setSleep(false); //ห้ามให้ WiFi Sleep พร้อมรับสัญญาณตลอดเวลา
    delay(500);
    
    //TO DO 6:
    // ทําการเชื่อมต่อเข้ากับ WiFi ของเรา

    while(!WiFi.isConnected()){
        // ถ้ายังเชื่อมต่อไม่ได้ให้เเสดงผล "..." ลง Serial monitor ทุกๆ 2 วิ 
        Serial.print("...");
        delay(2000);
    }
    Serial.println("WiFi Connected!");
    // ถ้าเชื่อมต่อเสร็จสิ้นจะขึ้นข้อความข้างบนใน Serial Monitor 
    Blynk.config(BLYNK_AUTH_TOKEN); //ตั้งค่าให้ Blynk ใช้ token ของเรา
    //TO DO 7:
    //เชื่อมกับ Blynk
    Serial.println("Blynk connected");
}

// ส่วนนี้จะเป็นส่วนที่จะรันตลอดตอนทํางาน
void loop()
{
    Blynk.run();
    // รัน Blynk ตลอดเวลา
}
