/*
SOM чип ELSOMIK OEM
Почта i.x.c.o.n@yandex.ru
Автор Дмитрий Витальевич Мельник
Рекомендации искать https://github.com/MikronMIK32/mik32-examples
*/

#include "mik32_hal_wdt.h"
#include "xprintf.h"

WDT_HandleTypeDef hwdt;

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

void setup(){
	Serial.begin(115200); //Иницилизация  сериал
	Serial.println("MIK32 START OK!"); //Посылаем сообщение, что удачный старт
	delay(3000); //Ждем 3 секунды
	/* Запуск таймера WDT */
	HAL_WDT_Start(&hwdt, WDT_TIMEOUT_DEFAULT);
	/* Сбросить значение WDT */
	HAL_WDT_Refresh(&hwdt, WDT_TIMEOUT_DEFAULT);
	while (1){//Тут сработает вачдог и перезагрузит плату
	}
}

void loop(){
}
