#ifndef MAIN_WINDOW_LABELS_H
#define MAIN_WINDOW_LABELS_H

// labels:
#define CONNECT_BUTTON_LABEL    "Соединиться"
#define SWITCH_TO_94_BTN_LABEL  "Переключить в режим 94 дБ"
#define SWITCH_TO_114_BTN_LABEL "Переключить в режим 114 дБ"
#define SET_COEFFS_BUTTON_LABEL "Отправить"
#define WRITE_MEM_BUTTON_LABEL  "Записать данные в память"
#define ERASE_MEM_BUTTON_LABEL  "Стереть память"
#define INFO_BUTTON_LABEL       "Справка"
#define CLOSE_BUTTON_LABEL      "Закрыть"
#define DEVICE_DATA_BUTTN_LABEL "Прочитать серийный номер и версию ПО"
#define DEVICE_DATA_WRITE_BUTTON_LABEL "Записать серийный номер"

#define CORRECTION_EDIT_LABEL   "Уровень"
#define P_EDIT_LABEL            "P"
#define I_EDIT_LABEL            "I"
#define D_EDIT_LABEL            "D"

#define DEVICE_NUMBER_LABEL     "Серийный номер"
#define SOFTWARE_VERSION_LABEL  "Версия ПО"
#define CHECKSUM_LABEL          "Контрольная сумма"

// mode labels:
#define MODE_94_LABEL           "94 dB"
#define MODE_114_LABEL          "114 dB"

#define CONNECTION_SUCCESS_LABEL "Установлено соединение по "
#define DATA_SENT_TO_RAM         "Данные записаны в RAM"
#define SWITCHED_TO_94_LABEL     "Переключен в режим 94 дБ"
#define SWITCHED_TO_114_LABEL    "Переключен в режим 114 дБ"
#define EEPROM_94_LABEL          "Данные записаны во FLASH для режима 94 дБ"
#define EEPROM_114_LABEL         "Данные записаны во FLASH для режима 114 дБ"
#define ID_WAS_WRITTEN           "Серийный номер записан во FLASH"
#define DEVICE_CHECKSUM_LABEL    "Контрольная сумма с устройства: "
#define HANDSHAKE_SUCCESS_LABEL  "Соединение с прибором установлено"
#define HANDSHAKE_FAIL_LABEL     "Не удалось установить соединение с прибором"

#define NUMERIC_WARNING          "Все поля должны иметь числовое значение"
#define ID_NUMERIC_WARNING       "Серийный номер должен иметь целочисленное значение"

#define TEMPERATURE_CORR_LABEL   "Температурная коррекция (y = kx + b):"
#define TEMPERATURE_CORR_K_LABEL "Коэффициент k"
#define TEMPERATURE_CORR_B_LABEL "Коэффициент b"
#define TEMPERATURE_WRITE_BUTTON_LABEL "Записать коэффициенты коррекции"
#define TEMPERATURE_READ_BUTTON_LABEL  "Прочитать коэффициенты коррекции"

#define TEMPERATURE_K_IS_INCORRECT "k выходит за допустимые пределы (-999..999)"
#define TEMPERATURE_B_IS_INCORRECT "b выходит за длпустимые пределы (-999..999)"




// dimensions:
#define MAIN_WINDOW_HEIGHT 500
#define MAIN_WINDOW_WIDTH  900

// fonts:
#define CONSOLE_FONT      "Courier"
#define CONSOLE_FONT_SIZE 11

// commands:
#define WRITE_DATA_TO_RAM_COMMAND_94  0x01
#define WRITE_DATA_TO_RAM_COMMAND_114 0x07
#define SWITCH_TO_94_COMMAND          0x05
#define SWITCH_TO_114_COMMAND         0x06
#define WRITE_94_TO_MEMORY_COMMAND    0x08
#define WRITE_114_TO_MEMORY_COMMAND   0x09
#define WRITE_DEVICE_ID_COMMAND       0x0A
#define READ_DEVICE_DATA_COMMAND      0x0B
#define READ_TEMPERATURE_CORR_COMMAND 0x0E
#define WRITE_TEMP_CORR_COMMAND       0x0F

// adc refs:
#define MODE_94_REF  "130"
#define MODE_114_REF "1400"

// default values for 94 dB:
#define P_DEFAULT    "0.0002"
#define I_DEFAULT    "0.000006"
#define D_DEFAULT    "0.000002"
#define BIAS_DEFAULT "0.0"
// default values for 114 dB:
#define P_DEFAULT_114    "0.00008"
#define I_DEFAULT_114    "0.000006"
#define D_DEFAULT_114    "0.000002"
#define BIAS_DEFAULT_114 "0.0"

#endif // MAIN_WINDOW_LABELS_H
