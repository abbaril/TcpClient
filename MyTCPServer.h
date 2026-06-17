#ifndef MYTCPSERVER_H
#define MYTCPSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QDebug>
#include <QList>


class MyTCPServer : public QObject
{
    Q_OBJECT


public:
    explicit MyTCPServer(int port , QObject *parent = nullptr);

    bool isStarted() const;

    void sendToAll(QString message);



signals:
    void newClientConnected();

    void clientDisConnect();

    void dataReceived(QString message);

private slots:

    void on_client_connecting();

    void clientDataReady();

    void clientDataDisconnected();

private:
    QTcpServer *_server;
    QList<QTcpSocket *> _socketsList;
    bool _isStarted;
};

#endif // MYTCPSERVER_H
