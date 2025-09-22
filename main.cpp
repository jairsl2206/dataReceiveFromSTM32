#include <QCoreApplication>
#include <QtSerialPort/QSerialPort>
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QSerialPort serialPort;

    QString buffer;

    // Configuración básica del puerto
    serialPort.setPortName("COM3"); // Cambia por el nombre correcto
    serialPort.setBaudRate(QSerialPort::Baud9600);
    serialPort.setDataBits(QSerialPort::Data8);
    serialPort.setParity(QSerialPort::NoParity);
    serialPort.setStopBits(QSerialPort::OneStop);
    serialPort.setFlowControl(QSerialPort::NoFlowControl);

    if (!serialPort.open(QIODevice::ReadOnly)) {
        qDebug() << "Error al abrir el puerto:" << serialPort.errorString();
        return 1;
    }

    QObject::connect(&serialPort, &QSerialPort::readyRead, [&serialPort, &buffer]() {
        QByteArray data = serialPort.readAll();
        buffer.append(QString::fromUtf8(data));

        while (buffer.contains("\r\n")) {
            int index = buffer.indexOf("\r\n");
            QString line = buffer.left(index);
            buffer.remove(0, index + 2); // eliminar línea procesada y CRLF
            qDebug() << "Mensaje completo recibido:" << line;
        }
    });

    /*QObject::connect(&serialPort, &QSerialPort::readyRead, [&serialPort]() {
        QByteArray data = serialPort.readAll();

        QString text = QString::fromUtf8(data);
        qDebug() << "Mensaje:" << data;
    });*/

    return a.exec();
}

