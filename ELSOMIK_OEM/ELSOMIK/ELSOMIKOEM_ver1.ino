/*
SOM чип ELSOMIK OEM
Почта i.x.c.o.n@yandex.ru
Автор Дмитрий Витальевич Мельник
Рекомендации искать https://github.com/MikronMIK32/mik32-examples
*/

#define VERSION "0.1"       //Версия  пакета
#define UART Serial         //На первом сериале UART и USB
#define RS485 Serial1       //Второй  сериал как RS485
#define BOUD_UART 115200    //Скорость передачи  данных
#define BOUD_RS485 115200   //Скорость передачи  данных
#define TIMEOUT_UART 20     //Таймаут ожидания данных
#define TIMEOUT_RS485 20    //Таймаут ожидания данных
#define SIZEBUF 64          //Размер массива для UART, RS485

#include "mik32_hal_wdt.h"
#include "xprintf.h"

WDT_HandleTypeDef hwdt;
char msgbuf[SIZEBUF];

void WDT_Init()
{
    hwdt.Instance = WDT;
    hwdt.Init.Clock = HAL_WDT_OSC32K;
    hwdt.Init.ReloadMs = 1000;
    if (HAL_WDT_Init(&hwdt, WDT_TIMEOUT_DEFAULT) != HAL_OK)
    {
        xprintf("ERROR: HAL_WDT_Init\n");
    }
}

void conf(){
  //Первичная конфигурация  платы  при  запуске, всю перефирию описывать тут
  UART.begin(BOUD_UART);
  UART.setTimeout(TIMEOUT_UART);
  RS485.begin(BOUD_RS485);
  RS485.setTimeout(TIMEOUT_RS485);
  WDT_Init();
  UART.println("USB init...");
}

void readdata(char msg[], int dataSource){ 
/*Переменные массив данных, си строка, источник получения  данных 0-UART, 1-RS485*/
  char buf[64];
  if(strncmp(msg, "VERSION", 7)==0)
  {    
    snprintf(buf, sizeof(buf), "VERSION:%s\r\n", VERSION);
    senddata(buf, dataSource);    
  }
  else if(strncmp(msg, "RESET", 5)==0){
    snprintf(buf, sizeof(buf), "RESET OK\r\n");
    senddata(buf, dataSource); 
    /* Запуск таймера WDT */
    HAL_WDT_Start(&hwdt, WDT_TIMEOUT_DEFAULT);
    /* Сбросить значение WDT */
    HAL_WDT_Refresh(&hwdt, WDT_TIMEOUT_DEFAULT);
    while (1){
    }
  }
}

void senddata(char msg[], int dataSource){
/*Отправлка реультата на полученный запрос в тот юарт с которого пришол запрос*/
  if(dataSource == 0){
    UART.print(msg);
  }
  else if(dataSource == 1){
    RS485.print(msg);
  }
}

void setup(){
  conf();     //Первичная конфигураци при старте чипа
}

void loop(){
  if(UART.available()){
    UART.readBytes(msgbuf, SIZEBUF);
    readdata(msgbuf, 0);  //0 значит  данные пришли с UART/USB
  }
  if(RS485.available()){
    RS485.readBytes(msgbuf, SIZEBUF);
    readdata(msgbuf, 1);  //1 значит  данные пришли с 2 SERIAL это RS485
  }
}