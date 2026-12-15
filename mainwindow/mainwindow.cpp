#include "mainwindow.h"

/**
 * @brief MainWindow::MainWindow
 * @param parent
 * @return none
 */
MainWindow::MainWindow(QWidget *parent) : QMainWindow{parent} {

    serialDriver = new SerialDriver;

    setupUi();
    setupConnections();

    updatePortsList();

}

MainWindow::~MainWindow() {

    delete(this -> serialDriver);

}

/**
 * @brief MainWindow::setupUi: function that setups layouts and ui elements
 * @param none
 * @return none
 */
void MainWindow::setupUi() {

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    setFixedSize(MAIN_WINDOW_WIDTH, MAIN_WINDOW_HEIGHT);

    mainLayout = new QHBoxLayout(central);

    setupButtonLayout();
    setupConsoleLayout();
    setupDeviceDataLayout();

    mainLayout -> addLayout(buttonLayout);
    mainLayout -> addLayout(deviceDataLayout);
    mainLayout -> addLayout(consoleLayout);

}

/**
 * @brief MainWindow::setupConnections
 * @param none
 * @return none
 */
void MainWindow::setupConnections() {

    // connecting Close button
    connect(closeButton, &QPushButton::clicked, this, &MainWindow::closeClicked);


    /*
    // connecting timer timeout for updating available ports:
    connect(timer, &QTimer::timeout, this, &MainWindow::updatePortsList);
    */

    // connecting Connect button
    connect(setConnectionButton, &QPushButton::clicked, this, &MainWindow::connectClicked);

    // connecting switcher to 94 dB
    connect(setModeButton94, &QPushButton::clicked, this, &MainWindow::switchClicked94);

    // connecting switcher to 114 dB
    connect(setModeButton114, &QPushButton::clicked, this, &MainWindow::switchClicked114);

    // connecting Send button
    connect(setCoeffsButton, &QPushButton::clicked, this, &MainWindow::sendDataClicked);

    // connecting Write Memory button
    connect(writeMemoryButton, &QPushButton::clicked, this, &MainWindow::writeMemory);

    // connecting Info button
    connect(infoButton, &QPushButton::clicked, this, &MainWindow::infoClicked);

    // connecting changing mode selector signal
    connect(modeSelector, &QComboBox::currentTextChanged, this, &MainWindow::modeSelectorChanged);

    // connecting signal of changing text in device ID line edit
    connect(deviceNumberEdit, &QLineEdit::textChanged, this, &MainWindow::updateWriteIdButton);

    // connecting signal of emergence of new bytes in serial buffer
    connect(serialDriver -> SerialPortObj, &QSerialPort::readyRead, this, &MainWindow::convertReadBytesToStrings);

    // connecting Read button
    connect(readDeviceDataButton, &QPushButton::clicked, this, &MainWindow::readDeviceDataClicked);

    // connecting Write id button
    connect(writeDeviceDataButton, &QPushButton::clicked, this, &MainWindow::writeIdClicked);

    // connecting signal of changing text in temp corr line edit
    connect(tempCorrection_b_edit, &QLineEdit::textChanged, this, &MainWindow::updateWriteTempCorrButton);

    // connecting signal of clicking the "Read Temp Corr" button
    connect(readTempCorrButton, &QPushButton::clicked, this, &MainWindow::readTempCorrButtonClicked);

    // connecting signal of clicking the "Write Temp Corr" button
    connect(writeTempCorrButton, &QPushButton::clicked, this, &MainWindow::writeTempCorrButtonClicked);

}

/**
 * @brief MainWindow::setupButtonLayout
 * @param none
 * @return none
 */
void MainWindow::setupButtonLayout() {

    buttonLayout = new QVBoxLayout();

    // implememnting buttons of main window:
    setConnectionButton = new QPushButton(CONNECT_BUTTON_LABEL);
    setModeButton94     = new QPushButton(SWITCH_TO_94_BTN_LABEL);
    setModeButton114    = new QPushButton(SWITCH_TO_114_BTN_LABEL);
    setCoeffsButton     = new QPushButton(SET_COEFFS_BUTTON_LABEL);
    writeMemoryButton   = new QPushButton(WRITE_MEM_BUTTON_LABEL);
    // eraseMemoryButton   = new QPushButton(ERASE_MEM_BUTTON_LABEL);
    infoButton          = new QPushButton(INFO_BUTTON_LABEL);
    closeButton         = new QPushButton(CLOSE_BUTTON_LABEL);

    // implementing drop-down menu for COM-port selection
    comPortSelector = new QComboBox();
    buttonLayout -> addWidget(comPortSelector);

    // implementing drop-down menu for mode selection
    modeSelector = new QComboBox();
    modeSelector -> addItem(MODE_94_LABEL);
    modeSelector -> addItem(MODE_114_LABEL);
    buttonLayout -> addWidget(modeSelector);

    // adding buttons to layout:
    buttonLayout -> addWidget(setConnectionButton);
    buttonLayout -> addWidget(setModeButton94);
    buttonLayout -> addWidget(setModeButton114);
    buttonLayout -> addWidget(setCoeffsButton);
    buttonLayout -> addWidget(writeMemoryButton);
    // buttonLayout -> addWidget(eraseMemoryButton);
    buttonLayout -> addWidget(infoButton);
    buttonLayout -> addWidget(closeButton);

    setCoeffsButton   -> setEnabled(false);
    writeMemoryButton -> setEnabled(false);
    // eraseMemoryButton -> setEnabled(false);
    setModeButton94   -> setEnabled(false);
    setModeButton114  -> setEnabled(false);

}

/**
 * @brief MainWindow::setupDeviceDataLayout
 * @param none
 * @return none
 */
void MainWindow::setupDeviceDataLayout() {

    deviceDataLayout = new QVBoxLayout();

    // defining labels for data info:
    QLabel *deviceNumberLabel    = new QLabel(this);
    QLabel *softwareVersionLabel = new QLabel(this);
    QLabel *checksumLabel        = new QLabel(this);

    // defining labels for temperature correction factors (k and b)
    QLabel *temperature_corr_header = new QLabel(this);
    QLabel *temperature_k_label = new QLabel(this);
    QLabel *temperature_b_label = new QLabel(this);

    // defining buttons:
    readDeviceDataButton         = new QPushButton(DEVICE_DATA_BUTTN_LABEL);

    writeDeviceDataButton        = new QPushButton(DEVICE_DATA_WRITE_BUTTON_LABEL);
    writeDeviceDataButton -> setEnabled(false);

    // defining line edits for data info:
    deviceNumberEdit    = new QLineEdit(this);

    softwareVersionEdit = new QLineEdit(this);
    softwareVersionEdit -> setReadOnly(true);

    checksumEdit        = new QLineEdit(this);
    checksumEdit -> setReadOnly(true);

    deviceNumberLabel    -> setText(DEVICE_NUMBER_LABEL);
    softwareVersionLabel -> setText(SOFTWARE_VERSION_LABEL);
    checksumLabel        -> setText(CHECKSUM_LABEL);

    // defining labels, line edits and buttons for temperature correction
    temperature_corr_header -> setText(TEMPERATURE_CORR_LABEL);
    temperature_k_label     -> setText(TEMPERATURE_CORR_K_LABEL);
    temperature_b_label     -> setText(TEMPERATURE_CORR_B_LABEL);

    tempCorrection_k_edit = new QLineEdit(this);
    tempCorrection_b_edit = new QLineEdit(this);

    writeTempCorrButton = new QPushButton(TEMPERATURE_WRITE_BUTTON_LABEL);
    readTempCorrButton  = new QPushButton(TEMPERATURE_READ_BUTTON_LABEL);

    writeTempCorrButton -> setEnabled(false);
    readTempCorrButton -> setEnabled(false);


    // adding widgets to layout
    deviceDataLayout -> addWidget(deviceNumberLabel);
    deviceDataLayout -> addWidget(deviceNumberEdit);

    deviceDataLayout -> addWidget(softwareVersionLabel);
    deviceDataLayout -> addWidget(softwareVersionEdit);

    deviceDataLayout -> addWidget(checksumLabel);
    deviceDataLayout -> addWidget(checksumEdit);

    deviceDataLayout -> addWidget(readDeviceDataButton);
    deviceDataLayout -> addWidget(writeDeviceDataButton);

    readDeviceDataButton  -> setEnabled(false);
    writeDeviceDataButton -> setEnabled(false);

    deviceDataLayout -> addWidget(temperature_corr_header);

    deviceDataLayout -> addWidget(temperature_k_label);
    deviceDataLayout -> addWidget(tempCorrection_k_edit);

    deviceDataLayout -> addWidget(temperature_b_label);
    deviceDataLayout -> addWidget(tempCorrection_b_edit);

    deviceDataLayout -> addWidget(writeTempCorrButton);
    deviceDataLayout -> addWidget(readTempCorrButton);

    deviceDataLayout -> addStretch();

}

/**
 * @brief MainWindow::setupConsoleLayout
 * @param parentWidget
 * @return none
 */
void MainWindow::setupConsoleLayout() {

    consoleLayout = new QVBoxLayout();

    console = new QPlainTextEdit();

    // setting font for console(QPlaintextEdit);
    QFont consoleFont(CONSOLE_FONT, CONSOLE_FONT_SIZE);
    consoleFont.setStyleHint(QFont::Monospace);
    console -> setFont(consoleFont);

    console -> setReadOnly(true);

    console -> setMaximumBlockCount(100);

    correctionEdit = new QLineEdit(MODE_94_REF);
    pCoeffEdit     = new QLineEdit(P_DEFAULT);
    iCoeffEdit     = new QLineEdit(I_DEFAULT);
    dCoeffEdit     = new QLineEdit(D_DEFAULT);

    // defining labels for line edits
    QLabel *correctionEditLabel = new QLabel(CORRECTION_EDIT_LABEL);
    QLabel *pEditLabel = new QLabel(P_EDIT_LABEL);
    QLabel *iEditLabel = new QLabel(I_EDIT_LABEL);
    QLabel *dEditLabel = new QLabel(D_EDIT_LABEL);

    // adding widgets to console layout
    consoleLayout -> addWidget(correctionEditLabel);
    consoleLayout -> addWidget(correctionEdit);

    consoleLayout -> addWidget(pEditLabel);
    consoleLayout -> addWidget(pCoeffEdit);

    consoleLayout -> addWidget(iEditLabel);
    consoleLayout -> addWidget(iCoeffEdit);

    consoleLayout -> addWidget(dEditLabel);
    consoleLayout -> addWidget(dCoeffEdit);

    // adding console
    consoleLayout -> addWidget(console);

}

/**
 * @brief MainWindow::updatePortsList
 */
void MainWindow::updatePortsList() {

    // adding available COM ports to COM port selector

    foreach(const QSerialPortInfo &info, QSerialPortInfo::availablePorts()) {

        comPortSelector -> addItem(info.portName());

    }

}

/**
 * @brief MainWindow::connectClicked
 * @param none
 * @return none
 */
void MainWindow::connectClicked() {

    // getting COM Port number from comPortSelector(ComboBox) and opening it
    serialDriver -> openSerialPort(this -> comPortSelector -> currentText());

    // writing message to console:
    if (serialDriver -> openedSuccesfully()) {

        console -> appendPlainText(CONNECTION_SUCCESS_LABEL + (this -> comPortSelector -> currentText()));

        serialDriver -> sendHandshake();

        QThread::msleep(50);

        #if (DEBUG_FACTOR == 0)
        // handshake was got
        if(serialDriver -> receivedBytes[0] == 0x0D) {

            console -> appendPlainText(HANDSHAKE_SUCCESS_LABEL);
            this -> deviceConnectionEstablished = true;

        }

        else {

            console -> appendPlainText(HANDSHAKE_FAIL_LABEL);

        }

        if (this -> deviceConnectionEstablished) {

            // enabling buttons after successful connection
            setCoeffsButton   -> setEnabled(true);
            setModeButton94   -> setEnabled(true);
            setModeButton114  -> setEnabled(true);
            writeMemoryButton -> setEnabled(true);

            readDeviceDataButton  -> setEnabled(true);
            writeDeviceDataButton -> setEnabled(true);

        }

        else
            return;

        #endif

        // enabling buttons after successful connection
        setCoeffsButton   -> setEnabled(true);
        setModeButton94   -> setEnabled(true);
        setModeButton114  -> setEnabled(true);
        writeMemoryButton -> setEnabled(true);

        readDeviceDataButton  -> setEnabled(true);
        writeDeviceDataButton -> setEnabled(true);

        readTempCorrButton -> setEnabled(true);

    }

    /*
    //debug----------------------------------------------------------------------//
    std::array<uint8_t, 20> combined = serialDriver -> combineArray(0.00001, 0.0000015, 0.00001, 0.000245, 3500);
    for(int i = 0; i < 20; i++) {

        std::cout << std::hex << std::setw(3) << static_cast<int>(combined[i]);

    }

    std::cout << std::endl;

    //---------------------------------------------------------------------------//
    */

}

/**
 * @brief MainWindow::sendDataClicked: function that handles click of Send button
 * @param none
 * @return none
 */
void MainWindow::sendDataClicked() {

    bool okP = false, okI = false, okD = false, okB = false;

    float pToSend = (this -> pCoeffEdit -> text()).toFloat(&okP);
    float iToSend = (this -> iCoeffEdit -> text()).toFloat(&okI);
    float dToSend = (this -> dCoeffEdit -> text()).toFloat(&okD);
    uint32_t correctionToSend = (this -> correctionEdit -> text()).toFloat(&okB); // is level (which is 130/1400 by default)

    bool ok = okP & okI & okD &okB;

    if (!ok) {

        console -> appendPlainText(NUMERIC_WARNING);
        return;

    }

    if (modeSelector -> currentText() == MODE_94_LABEL) {

        serialDriver -> sendCommand(pToSend, iToSend, dToSend, correctionToSend, 0, WRITE_DATA_TO_RAM_COMMAND_94);
        console -> appendPlainText(DATA_SENT_TO_RAM);

    }

    else {

        serialDriver -> sendCommand(pToSend, iToSend, dToSend, correctionToSend, 0, WRITE_DATA_TO_RAM_COMMAND_114);
        console -> appendPlainText(DATA_SENT_TO_RAM);

    }

    updateChecksumLineEdit();

    serialDriver -> requestChecksumFromDevice();

}

/**
 * @brief MainWindow::switchClicked94: function that sends command to switch to 94 dB mode
 * @param none
 * @return none
 */
void MainWindow::switchClicked94() {

    if (serialDriver->openedSuccesfully()) {

        serialDriver -> sendCommand(0, 0, 0, 0, 0, SWITCH_TO_94_COMMAND);

    }

    console -> appendPlainText(SWITCHED_TO_94_LABEL);

}

/**
 * @brief MainWindow::switchClicked114
 * @param none
 * @return none
 */
void MainWindow::switchClicked114() {

    if(serialDriver -> openedSuccesfully()) {

        serialDriver -> sendCommand(0, 0, 0, 0, 0, SWITCH_TO_114_COMMAND);

    }

    console -> appendPlainText(SWITCHED_TO_114_LABEL);

}

/**
 * @brief MainWindow::writeMemory
 * @param
 * @return
 */
void MainWindow::writeMemory() {

    if (serialDriver -> openedSuccesfully()) {

        // wriritng data for 94 dB mode
        if (modeSelector -> currentText() == MODE_94_LABEL) {

            // sending command to write contents of RAM to EEPROM
            serialDriver -> sendCommand(0.0, 0.0, 0.0, 0.0, 0, WRITE_94_TO_MEMORY_COMMAND);

            console -> appendPlainText(EEPROM_94_LABEL);

        }

        // wriritng data for 114 dB mode
        else {

            serialDriver -> sendCommand(0.0, 0.0, 0.0, 0.0, 0, WRITE_114_TO_MEMORY_COMMAND);
            console -> appendPlainText(EEPROM_114_LABEL);

        }

    }

}

/**
 * @brief MainWindow::isFloat
 * @param text
 * @return
 */
bool MainWindow::isFloat(QString *text) {

    pidValidator = new QDoubleValidator(-1.0, 1.0, 32, this);
    pidValidator -> setNotation(QDoubleValidator::StandardNotation);

    return false;
}

/**
 * @brief MainWindow::closeClicked
 * @param none
 * @return none
 */
void MainWindow::closeClicked() {

    this -> close();

}

/**
 * @brief MainWindow::modeSelectorChanged
 * @param none
 * @return none
 */
void MainWindow::modeSelectorChanged() {

    if (modeSelector -> currentText() == MODE_94_LABEL) {

        correctionEdit -> setText(MODE_94_REF);
        pCoeffEdit     -> setText(P_DEFAULT);
        iCoeffEdit     -> setText(I_DEFAULT);
        dCoeffEdit     -> setText(D_DEFAULT);

    }

    else if (modeSelector -> currentText() == MODE_114_LABEL) {

        correctionEdit -> setText(MODE_114_REF);
        pCoeffEdit     -> setText(P_DEFAULT_114);
        iCoeffEdit     -> setText(I_DEFAULT_114);
        dCoeffEdit     -> setText(D_DEFAULT_114);

    }

    else return;

}

/**
 * @brief MainWindow::infoClicked
 * @param none
 * @return none
 */
void MainWindow::infoClicked() {

    if(infoWindow == nullptr) {

        infoWindow = new InfoWindow(this);

    }

    infoWindow -> show();

}

/**
 * @brief MainWindow::updateWriteIdButton
 */
void MainWindow::updateWriteIdButton() {

    bool idEditEmpty = deviceNumberEdit -> text().isEmpty();

    writeDeviceDataButton -> setEnabled(!idEditEmpty);

}

/**
 * @brief MainWindow::deviceIdTextChanged
 */
void MainWindow::deviceIdTextChanged() {

    updateWriteIdButton();

}

/**
 * @brief MainWindow::readDeviceDataClicked
 */
void MainWindow::readDeviceDataClicked() {

    serialDriver -> sendCommand(0, 0, 0, 0, 0, READ_DEVICE_DATA_COMMAND);

}

void MainWindow::writeIdClicked() {

    uint32_t deviceIdToWrite = 0;
    bool conversionOk = false;

    deviceIdToWrite = static_cast<uint32_t>(deviceNumberEdit -> text().toUInt(&conversionOk));

    if (conversionOk) {

        serialDriver -> sendCommand(0, 0, 0, 0, deviceIdToWrite, WRITE_DEVICE_ID_COMMAND);
        console -> appendPlainText(ID_WAS_WRITTEN);

    }

    else {

        console -> appendPlainText(ID_NUMERIC_WARNING);

    }

    updateChecksumLineEdit();
    // serialDriver -> requestChecksumFromDevice();

}

/**
 * @brief MainWindow::convertReadBytesToStrings
 * @param bytes
 */
void MainWindow::convertReadBytesToStrings() {

    serialDriver -> readBytes();

    QThread::msleep(100);

    int size = serialDriver -> getReceiveBufferSize();

    qDebug() << "MainWindow::convertReadBytesToStrings:Read buffer size: "<< size;

    if (size < 20) return;

    // checking if checksum was got (receivedBytes[0] = 0x01)
    if(serialDriver -> receivedBytes[0] == 0x01) {

        qDebug() << "MainWindow::convertReadBytesToStrings:Checksum slot called";
        qDebug() << "MainWindow::convertReadBytesToStrings:Checksum:";
        qDebug() << serialDriver -> receivedBytes.toHex();

        checksumDevice = QString::number(serialDriver -> getChecksumFromArray(), 16);

        console -> appendPlainText(DEVICE_CHECKSUM_LABEL);
        console -> appendPlainText(checksumDevice);

        return;

    }

    if(serialDriver -> receivedBytes[0] == 0x0D) {

        qDebug() << "MainWindow::convertReadBytesToStrings:Handshake got";

        this -> deviceConnectionEstablished = true;


    }

    // checking if we got a temperature info
    if(serialDriver -> receivedBytes[19] == 0x1A) {

        qDebug() << "MainWindow::convertReadBytesToStrings: got a temperature info";

        convertTempCoeffsToStrings();

        return;

    }

    qDebug() << "MainWindow::convertReadBytesToStrings: slot called: convert bytes to strings";

    serialDriver -> parseBytes(&softwareVersion, &deviceId);
    serialDriver -> clearInputBuffer();

    // device data (device ID and software version were got). Update this fields
    updateDeviceInfoLines();

}

/**
 * @brief MainWindow::updateDeviceInfoLines
 */
void MainWindow::updateDeviceInfoLines() {

    deviceNumberEdit    -> setText(deviceId);
    softwareVersionEdit -> setText(softwareVersion);

}

/**
 * @brief MainWindow::updateChecksumLineEdit
 */
void MainWindow::updateChecksumLineEdit() {

    checksumEdit -> setText(QString::number(serialDriver -> getChecksum(), 16));

}

/**
 * @brief MainWindow::tempCorrKTextChanged
 */
void MainWindow::tempCorrKTextChanged() {

    updateWriteTempCorrButton();

}

/**
 * @brief MainWindow::tempCorrBTextChanged
 */
void MainWindow::tempCorrBTextChanged() {

    updateWriteTempCorrButton();

}

/**
 * @brief MainWindow::updateWriteTempCorrButton
 */
void MainWindow::updateWriteTempCorrButton() {

    bool editEmpty = ((tempCorrection_b_edit -> text().isEmpty()) || (tempCorrection_k_edit -> text().isEmpty()));
    bool editNumericK = false;
    bool editNumericB = false;

    tempCorrection_b_edit -> text().trimmed().toFloat(&editNumericK);
    tempCorrection_b_edit -> text().trimmed().toFloat(&editNumericB);

    writeTempCorrButton -> setEnabled(!editEmpty && editNumericB && editNumericK);
}

/**
 * @brief writeTempCorrButtonClicked
 */
void MainWindow::writeTempCorrButtonClicked() {

    float k = tempCorrection_k_edit -> text().trimmed().toFloat();
    float b = tempCorrection_b_edit -> text().trimmed().toFloat();

    if(k > 999 || k < -999) {

        qDebug() << "MainWindow::writeTempCorrButtonClicked(): k is out of range (-999..999)";
        console -> appendPlainText(TEMPERATURE_K_IS_INCORRECT);
        return;

    }

    if(b > 999 || b < -999) {

        qDebug() << "MainWindow::writeTempCorrButtonClicked(): b is out of range (-999..999)";
        console -> appendPlainText(TEMPERATURE_B_IS_INCORRECT);
        return;

    }

    serialDriver -> sendCommand(k, b, 0, 0, 0, WRITE_TEMP_CORR_COMMAND);

    updateChecksumLineEdit();

    QThread::msleep(100);

    // console -> appendPlainText(DEVICE_CHECKSUM_LABEL);
    // console -> appendPlainText(checksumDevice);
}

/**
 * @brief readTempCorrButtonClicked
 */
void MainWindow::readTempCorrButtonClicked() {

    serialDriver -> sendCommand(0, 0, 0, 0, 0, READ_TEMPERATURE_CORR_COMMAND);

}

/**
 * @brief MainWindow::convertTempCoeffsToStrings
 */
void MainWindow::convertTempCoeffsToStrings() {

    QThread::msleep(100);

    QString k = "", b = "";

    serialDriver -> parseTemperatureBytes(&k, &b);
    tempCorrection_k_edit -> setText(k);
    tempCorrection_b_edit -> setText(b);

}
