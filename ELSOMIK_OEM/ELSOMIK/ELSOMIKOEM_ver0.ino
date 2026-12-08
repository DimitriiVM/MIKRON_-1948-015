/*
SOM чип ELSOMIK OEM
Почта i.x.c.o.n@yandex.ru
Автор Дмитрий Витальевич Мельник
*/

#define VERSION "0.0"       //Версия  пакета
#define UART Serial         //На первом сериале UART и USB
#define RS485 Serial1       //Второй  сериал как RS485
#define BOUD_UART 115200    //Скорость передачи  данных
#define BOUD_RS485 115200   //Скорость передачи  данных
#define TIMEOUT_UART 20     //Таймаут ожидания данных
#define TIMEOUT_RS485 20    //Таймаут ожидания данных
#define SIZEBUF 64          //Размер массива для UART, RS485

char msgbuf[SIZEBUF];


void conf(){
  //Первичная конфигурация  платы  при  запуске, всю перефирию описывать тут
  UART.begin(BOUD_UART);
  UART.setTimeout(TIMEOUT_UART);
  RS485.begin(BOUD_RS485);
  RS485.setTimeout(TIMEOUT_RS485);
}

void readdata(char msg[], int dataSource){ 
/*Переменные массив данных, си строка, источник получения  данных 0-UART, 1-RS485*/
    if(strncmp(msg, "VERSION", 7)==0)
    {
      char buf[64];
      snprintf(buf, sizeof(buf), "VERSION:%s\r\n", VERSION);
      senddata(buf, dataSource);    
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