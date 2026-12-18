#include "chatclient.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>


chatClient::chatClient(QObject *parent)
    : QObject{parent}
{
    m_clientSocket = new QTcpSocket(this);

    connect(m_clientSocket, &QTcpSocket::connected, this, &chatClient::connected);
    connect(m_clientSocket, &QTcpSocket::readyRead, this, &chatClient::onReadyRead);
}

void chatClient::onReadyRead()
{
    QByteArray jsonData;
    QDataStream socketStream(m_clientSocket);
    socketStream.setVersion(QDataStream::Qt_5_12);

    // 无限循环读取
    for (;;) {
        socketStream.startTransaction();
        socketStream >> jsonData;
        if (socketStream.commitTransaction()) {
  //          emit messageReceived(QString::fromUtf8(jsonData));

            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
            if (parseError.error == QJsonParseError::NoError) {

                if (jsonDoc.isObject()) { // and is a JSON object
 //                   emit logMessage(QJsonDocument(jsonDoc).toJson(QJsonDocument::Compact));
                    emit jsonReceived( jsonDoc.object()); // parse the JSON
                }
            }

        } else {
            break;
        }
    }

}

void chatClient::sendMessage(const QString &text, const QString &type)
{
    if (m_clientSocket->state() != QAbstractSocket::ConnectedState)
        return;

    if (!text.isEmpty()) {
        // 创建绑定 socket 的数据流
        QDataStream serverStream(m_clientSocket);
        serverStream.setVersion(QDataStream::Qt_5_12);

        // 构造 JSON 对象
        QJsonObject message;
        message["type"] = type;
        message["text"] = text;

        // 序列化为二进制字节数组，通过流发送
        serverStream << QJsonDocument(message).toJson();
    }

}

void chatClient::connectToServer(const QHostAddress &address, quint16 port)
{
    m_clientSocket->connectToHost(address, port);
}

void chatClient::disconnectFromHost()
{
    m_clientSocket->disconnectFromHost();
}
