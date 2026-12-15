#include "com_port_driver.h"

/**
 * @brief SerialDriver::SerialDriver
 */
SerialDriver::SerialDriver() {

    this -> SerialPortObj = new QSerialPort();
    this -> ok = false;

    receivedBytes = {};
    checksum  = 0;

}

SerialDriver::~SerialDriver() {

    delete this -> SerialPortObj;

}

/**
 * @brief SerialDriver::openSerialPort
 * @param portName
 */
void SerialDriver::openSerialPort(const QString &portName) {

    this -> SerialPortObj -> setPortName(portName);
    this -> SerialPortObj -> setBaudRate(BAUD_RATE);
    this -> SerialPortObj -> setParity(QSerialPort::Parity::NoParity);
    this -> SerialPortObj -> setDataBits(QSerialPort::DataBits::Data8);
    this -> SerialPortObj -> setStopBits(QSerialPort::StopBits::OneStop);
    this -> SerialPortObj -> setFlowControl(QSerialPort::FlowControl::HardwareControl);

    this -> SerialPortObj -> open(QIODevice::ReadWrite);

    if (!this -> SerialPortObj -> isOpen()) {

        qDebug() << "SerialDriver::openSerialPort(): COM Port Error: " << this -> SerialPortObj -> error();
        this -> ok = false;

    }

    else {

        qDebug() << "SerialDriver::openSerialPort(): opening successful";
        this -> ok = true;

    }

}

/**
 * @brief SerialDriver::combineArray
 * @param pCoeff
 * @param iCoeff
 * @param dCoeff
 * @param corr
 * @param ref
 * @return none
 */
std::array<uint8_t, 20> SerialDriver::combineArray(const float pCoeff, const float iCoeff, const float dCoeff,
                                     const float corr, const uint32_t ref) {

    std::array<uint8_t, 20> result;

    // getting bytes from pCoeff float and storing them to array
    std::array<uint8_t, 4> pBytes = std::bit_cast<std::array<uint8_t, 4>>(pCoeff);

    // getting bytes from iCoeff
    std::array<uint8_t, 4> iBytes = std::bit_cast<std::array<uint8_t, 4>>(iCoeff);

    // getting bytes from dCoeff
    std::array<uint8_t, 4> dBytes = std::bit_cast<std::array<uint8_t, 4>>(dCoeff);

    // getting bytes from corr
    std::array<uint8_t, 4> corrBytes = std::bit_cast<std::array<uint8_t, 4>>(corr);

    // getting bytes from ref
    std::array<uint8_t, 4> refBytes  = std::bit_cast<std::array<uint8_t, 4>>(ref);

    // filling result:
    for(int i = 0; i < 4; i++) {

        result[3 - i] = pBytes[i];

    }

    for(int i = 0; i < 4; i++) {

        result[7 - i] = iBytes[i];

    }

    for(int i = 0; i < 4; i++) {

        result[11 - i] = dBytes[i];

    }

    for(int i = 0; i < 4; i++) {

        result[15 - i] = corrBytes[i];

    }

    for(int i = 0; i < 4; i++) {

        result[19 - i] = refBytes[i];

    }

    return result;

}

/**
 * @brief SerialDriver::sendCommand
 * @param data
 * @param command
 */
void SerialDriver::sendCommand(const float pCoeff, const float iCoeff, const float dCoeff,
                               const float corr,
                               const uint32_t ref, uint8_t command) {

    std::array<uint8_t, 20> toSend = combineArray(pCoeff, iCoeff, dCoeff, corr, ref);
    QByteArray qToSend;

    // converting std::array to QByteArray
    for(int i = 0; i < toSend.size(); i++) {

        qToSend.append(toSend[i]);

    }

    // appending command to the end of array
    qToSend.append(command);

    for(int i = 0; i < qToSend.size(); i++) {

        std::cout << std::hex << std::setw(2) << static_cast<int>(qToSend[i]) << " ";

    }

    std::cout << std::endl;

    // writing data to serial port:
    qint64 bytesWritten = SerialPortObj -> write(qToSend);

    if(SerialPortObj -> waitForBytesWritten(10000)) {

        qDebug() << "SerialDriver::sendCommand(): Bytes written successfully";

    }

    else {

        qDebug() << "SerialDriver::sendCommand(): Failed to write to serial port" << SerialPortObj -> errorString();

    }

    // calculating checksum
    this -> checksum = calculateChecksum(toSend);

    clearOutputBuffer();

}

/**
 * @brief SerialDriver::openedSuccesfully
 * @return
 */
bool SerialDriver::openedSuccesfully() {

    return this -> ok;

}

/**
 * @brief SerialDriver::readBytes
 * @param none
 * @return std::array<uint8_t, 20> result
 */
void SerialDriver::readBytes() {

    std::array<uint8_t, 20> result = {};

    QByteArray serialData = SerialPortObj -> readAll();

    this -> receivedBytes = serialData;

}

/**
 * @brief parseBytes
 * @param pSoftwareVersion
 * @param pDeviceId
 */
void SerialDriver::parseBytes(QString *pSoftwareVersion, QString *pDeviceId) {

    QByteArray bytes = this -> receivedBytes;

    std::array<uint8_t, 4> softVerArray = {};
    std::array<uint8_t, 4> deviceIdArray = {};

    for (int i = 0; i < softVerArray.size(); i++) {

        softVerArray[i] = bytes[16 + i];

    }

    for (int i = 0; i < deviceIdArray.size(); i++) {

        deviceIdArray[i] = bytes[15 - i];

    }

    /*----------------------------------------*/
    for (int i = 0; i < softVerArray.size(); i++) {

        std::cout << std::hex << std::setw(3) << static_cast<int>(softVerArray[i]) << " ";

    }

    std::cout << std::endl;

    for (int i = 0; i < deviceIdArray.size(); i++) {

        std::cout << std::hex << std::setw(3) << static_cast<int>(deviceIdArray[i]) << " ";

    }
    /*----------------------------------------*/

    // building deviceId and version from bytes
    uint32_t deviceId = std::bit_cast<uint32_t>(deviceIdArray);
    float    version  = std::bit_cast<float>(softVerArray);

    *pDeviceId        = QString::number(deviceId);
    *pSoftwareVersion = QString::number(version, 'f', 1);

    /*----------------------------------------*/
    qDebug() << "SerialDriver::parseBytes(): version: "  << *pSoftwareVersion;
    qDebug() << "SerialDriver::parseBytes(): deviceId: " << *pDeviceId;
    /*----------------------------------------*/

 }

/**
 * @brief SerialDriver::getReceiveBufferSize
 * @return
 */
int SerialDriver::getReceiveBufferSize() {

    return this -> receivedBytes.size();

}

/**
 * @brief SerialDriver::clearInputBuffer
 */
void SerialDriver::clearInputBuffer() {

    SerialPortObj -> clear(QSerialPort::Input);

}

/**
 * @brief SerialDriver::clearOutputBuffer
 */
void SerialDriver::clearOutputBuffer() {

    SerialPortObj -> clear(QSerialPort::Output);

}

/**
 * @brief SerialDriver::calculateChecksum
 * @param arrayToSend
 * @return result
 */
uint32_t SerialDriver::calculateChecksum(QByteArray arrayToSend) {

    uint32_t result = 0;

    for (int i = 0; i < arrayToSend.size(); i++) {

        result += arrayToSend[i];

    }

    QString checksum = QString::number(result, 16);
    qDebug() << checksum;

    return result;

}

/**
 * @brief SerialDriver::calculateChecksum
 * @param arrayToSend
 * @return result
 */
uint32_t SerialDriver::calculateChecksum(std::array<uint8_t, 20> arrayToSend) {

    uint32_t result = 0;

    for(int i = 0; i < arrayToSend.size(); i++) {

        result += arrayToSend[i];

    }

    return result;

}

/**
 * @brief SerialDriver::getChecksum
 * @return this -> checksum
 */
uint32_t SerialDriver::getChecksum() {

    return this -> checksum;

}

/**
 * @brief SerialDriver::requestChecksumFromDevice
 */
void SerialDriver::requestChecksumFromDevice() {

    // sending command to get checksum from device
    sendCommand(0, 0, 0, 0, 0, REQUEST_CHECKSUM_COMMAND);

}

/**
 * @brief SerialDriver::getChecksumFromArray
 * @return
 */
uint32_t SerialDriver::getChecksumFromArray() {

    QByteArray bytes = this -> receivedBytes;
    uint32_t result = 0;
    std::array<uint8_t, 4> checksumBytes = {};

    // getting bytes 8-11 from array:
    for(int i = 0; i < 4; i++) {

        checksumBytes[i] = bytes[11 - i];

    }

    result = std::bit_cast<uint32_t>(checksumBytes);

    return result;

}

/**
 * @brief SerialDriver::sendHandshake function that sends handhshake command to a device. It is executed right after
 *        connection to serial port
 */
void SerialDriver::sendHandshake() {

    sendCommand(0, 0, 0, 0,0, HANDSHAKE_COMMAND);

}

/**
 * @brief SerialDriver::parseTemperatureBytes parses received array of bytes to the K and B of
 *        temperature coefficients
 * @param pK pointer to the string where K will be stored
 * @param pB pointer to the string where B will be stored
 */
void SerialDriver::parseTemperatureBytes(QString *pK, QString *pB) {

    QByteArray bytes = this -> receivedBytes;

    qDebug() << "SerialDriver::parseTemperatureBytes(): parseTempBytes: bytes:" << bytes;

    std::array<uint8_t, 4> kArr = {};
    std::array<uint8_t, 4> bArr = {};

    // getting k and b
    for (int i = 0; i < 4; ++i) {

        kArr[i] = bytes[7 - i];
        bArr[i] = bytes[11 - i];

    }

    // converting to floats
    float kFloat = std::bit_cast<float>(kArr);
    float bFloat = std::bit_cast<float>(bArr);

    *pK = QString::number(kFloat);
    *pB = QString::number(bFloat);
}
