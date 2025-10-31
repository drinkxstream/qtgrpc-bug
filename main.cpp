#include <QCoreApplication>
#include <QObject>
#include <QSslConfiguration>
#include <QtGrpc/QGrpcChannelOptions>
#include <QtGrpc>
#include <greeter/v1/greeter_service.qpb.h>
#include <greeter/v1/greeter_service_client.grpc.qpb.h>

int main(int argc, char *argv[])
{
  QCoreApplication app(argc, argv);

  QUrl host = QUrl("<URL>");
  QGrpcChannelOptions channel_options = QGrpcChannelOptions();
  QSslConfiguration ssl_config = QSslConfiguration::defaultConfiguration();
  ssl_config.setAllowedNextProtocols({QSslConfiguration::ALPNProtocolHTTP2});
  channel_options.setSslConfiguration(ssl_config);
  std::shared_ptr<QGrpcHttp2Channel> channel = std::make_shared<QGrpcHttp2Channel>(host, channel_options);

  greeter::v1::GreeterService::Client greeterService;
  greeterService.attachChannel(channel);

  QTimer* timer = new QTimer(&app);
  QObject::connect(timer, &QTimer::timeout, [&greeterService, &app]() {
    greeter::v1::SayHelloRequest request;
    request.setName("World");

    std::unique_ptr<QGrpcCallReply> reply = greeterService.SayHello(request);
    const QGrpcCallReply *reply_ptr = reply.get();
    QObject::connect(
        reply_ptr, &QGrpcCallReply::finished, &app,
        [reply = std::move(reply), &app](const QGrpcStatus &status) {
          if (!status.isOk())
          {
            qWarning() << "Error: " + status.message();
            return;
          }

          const std::optional<greeter::v1::SayHelloResponse> response = reply->read<greeter::v1::SayHelloResponse>();
          if (response.has_value())
          {
            qDebug() << "Response: " << response->message();
          }
        },
        Qt::SingleShotConnection);
  });

  timer->start(10000);

  return app.exec();
}
