#include "InstallWorker.h"
#include <QThread>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QStandardPaths>

#ifdef Q_OS_WIN
#include <windows.h>
#include <shlobj.h>
#include <objbase.h>
#endif

InstallWorker::InstallWorker(QString targetPath) : m_targetPath(std::move(targetPath)) {}

void InstallWorker::process() {
    emit progressUpdate(5, "正在准备安装文件...");

    QString resZipPath = ":/MikeList.zip";
    QString tempZipPath = m_targetPath + "/install_temp.zip";

    QDir dir;
    if (!dir.exists(m_targetPath)) dir.mkpath(m_targetPath);

    if (QFile::exists(resZipPath)) {
        if (QFile::exists(tempZipPath)) QFile::remove(tempZipPath);
        QFile::copy(resZipPath, tempZipPath);
        QFile::setPermissions(tempZipPath, QFileDevice::WriteOwner | QFileDevice::ReadOwner);
    } else {
        emit progressUpdate(0, "错误：找不到内置资源包");
        return;
    }

    emit progressUpdate(20, "正在解压文件...");

    QProcess process;
    QString cmd = QString("Expand-Archive -Path '%1' -DestinationPath '%2' -Force")
                  .arg(QDir::toNativeSeparators(tempZipPath), QDir::toNativeSeparators(m_targetPath));

    process.start("powershell.exe", {"-NoProfile", "-ExecutionPolicy", "Bypass", "-Command", cmd});

    int fakeStep = 20;
    while (!process.waitForFinished(100)) {
        if (fakeStep < 85) {
            fakeStep++;
            emit progressUpdate(fakeStep, "正在安装必要文件...");
        }
    }

    QFile::remove(tempZipPath);

    if (process.exitCode() == 0) {
        emit progressUpdate(90, "正在创建桌面快捷方式...");
        createShortcut();
        emit progressUpdate(100, "安装成功！");
    } else {
        emit progressUpdate(0, "安装失败：解压过程出错");
    }
    emit finished();
}

void InstallWorker::createShortcut() {
#ifdef Q_OS_WIN
    QDir baseDir(m_targetPath);
    QString appPath = QDir::toNativeSeparators(baseDir.absoluteFilePath("MikeList.exe"));
    QString workDir = QDir::toNativeSeparators(baseDir.absolutePath());
    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    QString linkPath = QDir::toNativeSeparators(desktopPath + "/Mike清单.lnk");
    qDebug() << "Checking EXE path:" << appPath << " Exists:" << QFile::exists(appPath);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hr)) return;
    IShellLinkW* pShellLink = nullptr; // 使用 W 版本显式处理宽字符
    hr = CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_IShellLinkW, (void**)&pShellLink);

    if (SUCCEEDED(hr)) {
        pShellLink->SetPath(reinterpret_cast<LPCWSTR>(appPath.utf16()));
        pShellLink->SetWorkingDirectory(reinterpret_cast<LPCWSTR>(workDir.utf16()));
        pShellLink->SetIconLocation(reinterpret_cast<LPCWSTR>(appPath.utf16()), 0);
        IPersistFile* pPersistFile = nullptr;
        if (SUCCEEDED(pShellLink->QueryInterface(IID_IPersistFile, (void**)&pPersistFile))) {
            pPersistFile->Save(reinterpret_cast<LPCWSTR>(linkPath.utf16()), TRUE);
            pPersistFile->Release();
        }
        pShellLink->Release();
    }
    CoUninitialize();
#endif
}