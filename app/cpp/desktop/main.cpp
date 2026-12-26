// Qt Widgets desktop shell. The same local UI is used by the browser fallback.
#include <QApplication>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QIcon>
#include <QMainWindow>
#include <QMessageBox>
#include <QProcess>
#include <QUrl>
#include <QWebEngineDownloadRequest>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineView>

class ExternalPage final : public QWebEnginePage
{
public:
    explicit ExternalPage(QObject* parent) : QWebEnginePage(parent) {}
protected:
    bool acceptNavigationRequest(const QUrl& url, NavigationType, bool) override
    {
        if (url.scheme() == "https") QDesktopServices::openUrl(url);
        if (url.scheme() != "about") deleteLater();
        return false;
    }
};
class LocalPage final : public QWebEnginePage
{
public:
    explicit LocalPage(QObject* parent) : QWebEnginePage(parent) {}
protected:
    bool acceptNavigationRequest(const QUrl& url, NavigationType type, bool isMainFrame) override
    {
        if (url.scheme() == "http" && url.host() == "127.0.0.1" && url.port() == 8765) return true;
        if (url.scheme() == "about" || url.scheme() == "blob") return true;
        if (isMainFrame && type == NavigationTypeLinkClicked && url.scheme() == "https") QDesktopServices::openUrl(url);
        return false;
    }
    QWebEnginePage* createWindow(WebWindowType) override
    {
        // Open reference and feedback links in the system browser.
        return new ExternalPage(this);
    }
};
class Window final : public QMainWindow
{
public:
    Window()
    {
        auto* view = new QWebEngineView(this);
        m_page = new LocalPage(view);
        view->setPage(m_page);
        setCentralWidget(view);
        setWindowTitle("GeneApp 0.9.1");
        setWindowIcon(QIcon(QCoreApplication::applicationDirPath() + "/web/favicon.svg"));
        resize(1280, 850);
        setMinimumSize(400, 520);
        connect(m_page, &QWebEnginePage::windowCloseRequested, this, [this]
        {
            m_closeApproved = true;
            close();
        });
        connect(m_page->profile(), &QWebEngineProfile::downloadRequested, this, [this](QWebEngineDownloadRequest* download)
        {
            const QString selected = QFileDialog::getSaveFileName(this, "GeneApp", download->suggestedFileName(), "GeneApp (*.json)");
            if (selected.isEmpty()) { download->cancel(); return; }
            const QFileInfo file(selected);
            download->setDownloadDirectory(file.absolutePath());
            download->setDownloadFileName(file.fileName());
            download->accept();
        });
        view->load(QUrl("http://127.0.0.1:8765/"));
    }
protected:
    void closeEvent(QCloseEvent* event) override
    {
        if (m_closeApproved) event->accept();
        else
        {
            event->ignore();
            m_page->triggerAction(QWebEnginePage::RequestClose);
        }
    }
private:
    LocalPage* m_page = nullptr;
    bool m_closeApproved = false;
};

int main(int argc, char** argv)
{
    QApplication application(argc, argv);
    QProcess backend;
    const auto directory = QCoreApplication::applicationDirPath();
#ifdef _WIN32
    backend.setProgram(directory + "/geneapp.exe");
#else
    backend.setProgram(directory + "/geneapp");
#endif
    backend.setArguments({"--web", directory + "/web"});
    backend.start();
    if (!backend.waitForStarted(5000) || !backend.waitForReadyRead(5000) ||
        !backend.readAllStandardOutput().contains("READY"))
    {
        QMessageBox::critical(nullptr, "GeneApp", "Не удалось запустить ядро GeneApp.\nCould not start the GeneApp service.\n" + QString::fromUtf8(backend.readAllStandardError()));
        backend.kill();
        backend.waitForFinished();
        return 1;
    }
    Window window;
    window.show();
    const auto status = application.exec();
    backend.terminate();
    if (!backend.waitForFinished(2000)) { backend.kill(); backend.waitForFinished(); }
    return status;
}
