// SPDX-License-Identifier: GPL-3.0-only
#include "PrismBridge.h"
#include "BloomGraph.h"
#include "BloomProfile.h"
#include "Application.h"
#include "HardwareInfo.h"
#include "settings/SettingsObject.h"

#include <QCheckBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QProcess>
#include <QPushButton>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QThread>
#include <QTimer>
#include <QVBoxLayout>

namespace Flower {
namespace {
bool samePath(const QString& a, const QString& b)
{
#ifdef Q_OS_WIN
    return a.compare(b, Qt::CaseInsensitive) == 0;
#else
    return a == b;
#endif
}

QString guessExecutable()
{
#ifdef Q_OS_WIN
    const QStringList candidates{
        QDir(qEnvironmentVariable("LOCALAPPDATA")).filePath("Programs/PrismLauncher/prismlauncher.exe"),
        QDir(qEnvironmentVariable("ProgramFiles")).filePath("PrismLauncher/prismlauncher.exe"),
        QDir(qEnvironmentVariable("LOCALAPPDATA")).filePath("PrismLauncher/prismlauncher.exe")
    };
    for (const auto& path : candidates)
        if (QFileInfo(path).isFile()) return QDir::toNativeSeparators(path);
#endif
    return QStandardPaths::findExecutable("prismlauncher");
}

QString guessRoot(const QString& exe)
{
    if (!exe.isEmpty()) {
        const auto portable = QFileInfo(exe).absolutePath();
        if (QFileInfo(QDir(portable).filePath("prismlauncher.cfg")).isFile()) return portable;
    }
#ifdef Q_OS_WIN
    const auto appdata = qEnvironmentVariable("APPDATA");
    if (!appdata.isEmpty()) return QDir(appdata).filePath("PrismLauncher");
#endif
    return {};
}

// Only use an independently initialised Prism directory; never pass Flower's
// data directory, or inspect accounts.json, tokens or other credential files.
QString prismRoot(const QString& path)
{
    if (path.isEmpty()) return {};
    const auto root = QDir(path).canonicalPath();
    const auto flower = QDir(APPLICATION->dataRoot()).canonicalPath();
    if (root.isEmpty() || flower.isEmpty() || samePath(root, flower)) return {};
    if (!QFileInfo(QDir(root).filePath("prismlauncher.cfg")).isFile()) return {};
    return root;
}

QString instanceId(const QString& root, const QString& folder)
{
    if (root.isEmpty() || folder.isEmpty()) return {};
    const auto instances = QDir(QDir(root).filePath("instances")).canonicalPath();
    const auto chosen = QDir(folder).canonicalPath();
    if (chosen.isEmpty() || instances.isEmpty() ||
        !samePath(QFileInfo(chosen).absolutePath(), instances)) return {};
    if (!QFileInfo(QDir(chosen).filePath("instance.cfg")).isFile()) return {};
    QFile file(QDir(chosen).filePath("mmc-pack.json"));
    if (!file.open(QIODevice::ReadOnly) || file.size() > 1024*1024) return {};
    const auto doc = QJsonDocument::fromJson(file.readAll());
    bool mc = false, fabric = false;
    for (const auto& item : doc.object().value("components").toArray()) {
        const auto component = item.toObject();
        const auto uid = component.value("uid").toString();
        const auto version = component.value("version").toString();
        if (uid == "net.minecraft") mc = version == "1.21.11";
        if (uid == "net.fabricmc.fabric-loader") fabric = !version.isEmpty();
    }
    return mc && fabric ? QFileInfo(chosen).fileName() : QString();
}

QString gameRoot(const QString& instance)
{
    QDir folder(instance);
    if (folder.exists(".minecraft") && !folder.exists("minecraft")) return folder.filePath(".minecraft");
    return folder.filePath("minecraft");
}
}

void showPrismBridge(QWidget* parent)
{
    auto* settings = APPLICATION->settings();
    QDialog dialog(parent);
    dialog.setWindowTitle(QObject::tr("Play via Prism"));
    dialog.setMinimumWidth(680);
    dialog.resize(850, 620);
    auto* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(20, 18, 20, 18);
    auto* title = new QLabel(QObject::tr("Play via Prism Launcher"), &dialog);
    auto font = title->font(); font.setPointSize(22); font.setBold(true); title->setFont(font);
    layout->addWidget(title);
    auto* intro = new QLabel(QObject::tr("Temporary Windows launch integration. Prism manages your Microsoft sign-in and owns the imported instance. Flower never reads or copies credentials."), &dialog);
    intro->setWordWrap(true);
    layout->addWidget(intro);
    auto* setup = new QGroupBox(QObject::tr("Connection"), &dialog);
    auto* form = new QFormLayout(setup);
    auto* exe = new QLineEdit(settings->get("FlowerPrismExecutable").toString(), setup);
    auto* root = new QLineEdit(settings->get("FlowerPrismRoot").toString(), setup);
    auto* instance = new QLineEdit(settings->get("FlowerPrismInstance").toString(), setup);
    if (exe->text().isEmpty()) exe->setText(guessExecutable());
    if (root->text().isEmpty()) root->setText(guessRoot(exe->text()));
    exe->setReadOnly(true); root->setReadOnly(true); instance->setReadOnly(true);
    auto row = [&](QLineEdit* field, QPushButton* browse) {
        auto* box = new QHBoxLayout;
        box->addWidget(field, 1); box->addWidget(browse);
        return box;
    };
    auto* chooseExe = new QPushButton(QObject::tr("Browse"), setup);
    auto* chooseRoot = new QPushButton(QObject::tr("Browse"), setup);
    auto* chooseInstance = new QPushButton(QObject::tr("Browse"), setup);
    form->addRow(QObject::tr("Prism executable"), row(exe, chooseExe));
    form->addRow(QObject::tr("Prism data folder"), row(root, chooseRoot));
    form->addRow(QObject::tr("Imported instance"), row(instance, chooseInstance));
    auto* status = new QLabel(setup);
    status->setWordWrap(true); status->setTextFormat(Qt::PlainText);
    form->addRow(status);
    layout->addWidget(setup);

    auto* actions = new QHBoxLayout;
    auto* open = new QPushButton(QObject::tr("1. Open Prism"), &dialog);
    auto* import = new QPushButton(QObject::tr("2. Import Flower Client"), &dialog);
    auto* play = new QPushButton(QObject::tr("3. Play via Prism"), &dialog);
    play->setObjectName("flowerPrimary");
    actions->addWidget(open); actions->addWidget(import); actions->addWidget(play);
    layout->addLayout(actions);
    auto* benchmark = new QCheckBox(QObject::tr("Enable local frame-time logging in the new imported instance"), &dialog);
    benchmark->setChecked(true);
    layout->addWidget(benchmark);
    auto* note = new QLabel(QObject::tr("Sign in and finish importing inside Prism first. Then use Browse beside Imported instance and select its folder (Prism → right-click instance → Instance Folder). Import creates a separate copy; it does not sync worlds, settings or accounts."), &dialog);
    note->setWordWrap(true);
    layout->addWidget(note);

    auto* performance = new QGroupBox(QObject::tr("Bloom · Prism instance benchmark"), &dialog);
    auto* metrics = new QVBoxLayout(performance);
    auto* stats = new QLabel(performance);
    stats->setTextFormat(Qt::PlainText); stats->setWordWrap(true);
    metrics->addWidget(stats);
    auto* graph = new Bloom::Graph(performance);
    metrics->addWidget(graph, 1);
    auto* recommendation = new QLabel(performance);
    recommendation->setWordWrap(true);
    metrics->addWidget(recommendation);
    layout->addWidget(performance, 1);
    auto* close = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    layout->addWidget(close);
    QObject::connect(close, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    auto validExe = [&] {
        if (exe->text().isEmpty()) return false;
        QFileInfo info(exe->text());
#ifdef Q_OS_WIN
        return info.isFile() && info.fileName().compare("prismlauncher.exe", Qt::CaseInsensitive) == 0;
#else
        return info.isFile() && info.isExecutable() && info.fileName() == "prismlauncher";
#endif
    };
    auto save = [&] {
        settings->set("FlowerPrismExecutable", exe->text());
        settings->set("FlowerPrismRoot", root->text());
        settings->set("FlowerPrismInstance", instance->text());
    };
    auto refresh = [&] {
        const auto selectedRoot = prismRoot(root->text());
        const auto id = instanceId(selectedRoot, instance->text());
        open->setEnabled(validExe());
        import->setEnabled(validExe() && !selectedRoot.isEmpty());
        play->setEnabled(validExe() && !id.isEmpty());
        status->setText(!validExe() ? QObject::tr("Browse for your installed prismlauncher.exe.") :
            selectedRoot.isEmpty() ? QObject::tr("Open Prism to initialise it, then choose its data folder containing prismlauncher.cfg.") :
            id.isEmpty() ? QObject::tr("Import the pack, then choose its Fabric 1.21.11 instance folder.") :
            QObject::tr("Linked instance: %1").arg(id));
        auto mode = Bloom::suggestedMode(QThread::idealThreadCount(), HardwareInfo::totalRamMiB(), HardwareInfo::availableRamMiB());
        auto profile = Bloom::recommend(mode, HardwareInfo::totalRamMiB(), HardwareInfo::availableRamMiB());
        const auto name = mode == Bloom::Mode::Balanced ? QObject::tr("Balanced") :
            mode == Bloom::Mode::Competitive ? QObject::tr("Competitive PvP") : QObject::tr("Extreme FPS");
        recommendation->setText(profile.valid() ?
            QObject::tr("Suggested %1: %2 MiB maximum heap, %3 render / %4 simulation chunks. Set these inside Prism or Minecraft; Flower does not edit Prism settings.")
                .arg(name).arg(profile.maxMiB).arg(profile.renderDistance).arg(profile.simulationDistance) :
            QObject::tr("Not enough available RAM for a safe automatic preset."));
        stats->setText(QObject::tr("No measured samples yet. Import with local logging enabled, launch in Prism, then return here."));
        graph->setSamples({});
        if (id.isEmpty()) return;
        QFile log(QDir(gameRoot(QDir(instance->text()).canonicalPath())).filePath("logs/latest.log"));
        if (!log.open(QIODevice::ReadOnly)) return;
        if (!log.seek(qMax(qint64(0), log.size() - qint64(512*1024)))) return;
        const auto tail = QString::fromUtf8(log.read(512*1024));
        const QRegularExpression pattern(QStringLiteral(
            R"(Bloom benchmark: ([0-9]+[.][0-9]+) average FPS · ([0-9]+[.][0-9]+) p99-equivalent FPS · ([0-9]+[.][0-9]+) ms p99 · ([0-9]+) frames \(rolling window\))"));
        auto matches = pattern.globalMatch(tail);
        QVector<Bloom::Sample> samples;
        QRegularExpressionMatch last;
        while (matches.hasNext()) {
            auto match = matches.next();
            const double fps = match.captured(1).toDouble(), ms = match.captured(3).toDouble();
            if (!std::isfinite(fps) || !std::isfinite(ms) || fps <= 0 || ms <= 0) continue;
            samples.append({fps, ms});
            if (samples.size() > 30) samples.removeFirst();
            last = match;
        }
        graph->setSamples(std::move(samples));
        if (last.hasMatch())
            stats->setText(QObject::tr("Average FPS: %1   |   p99: %2 ms   |   p99-equivalent FPS: %3\nLatest recorded sample · refreshed every three seconds")
                .arg(last.captured(1), last.captured(3), last.captured(2)));
    };
    auto launch = [&](const QStringList& args, bool requireRoot) {
        if (!validExe()) return false;
        const auto selectedRoot = prismRoot(root->text());
        if (requireRoot && selectedRoot.isEmpty()) return false;
        QStringList full;
        if (!selectedRoot.isEmpty()) full << "--dir" << selectedRoot;
        full << args;
        const auto executable = QFileInfo(exe->text()).absoluteFilePath();
        save();
        if (!QProcess::startDetached(executable, full, QFileInfo(executable).absolutePath())) {
            QMessageBox::warning(&dialog, QObject::tr("Prism Launcher"), QObject::tr("Could not start Prism Launcher."));
            return false;
        }
        return true;
    };

    QObject::connect(chooseExe, &QPushButton::clicked, &dialog, [&] {
#ifdef Q_OS_WIN
        const auto path = QFileDialog::getOpenFileName(&dialog, QObject::tr("Select Prism Launcher"), exe->text(), QObject::tr("Prism Launcher (prismlauncher.exe)"));
#else
        const auto path = QFileDialog::getOpenFileName(&dialog, QObject::tr("Select Prism Launcher"), exe->text());
#endif
        if (path.isEmpty()) return;
        exe->setText(path);
        if (prismRoot(root->text()).isEmpty()) root->setText(guessRoot(path));
        save(); refresh();
    });
    QObject::connect(chooseRoot, &QPushButton::clicked, &dialog, [&] {
        auto path = QFileDialog::getExistingDirectory(&dialog, QObject::tr("Choose Prism data folder"), root->text());
        if (path.isEmpty()) return;
        if (prismRoot(path).isEmpty()) {
            QMessageBox::warning(&dialog, QObject::tr("Prism data folder"), QObject::tr("Choose an initialised Prism directory containing prismlauncher.cfg, not the Flower data folder."));
            return;
        }
        root->setText(path); instance->clear(); save(); refresh();
    });
    QObject::connect(chooseInstance, &QPushButton::clicked, &dialog, [&] {
        auto path = QFileDialog::getExistingDirectory(&dialog, QObject::tr("Choose imported Prism instance"), QDir(root->text()).filePath("instances"));
        if (path.isEmpty()) return;
        if (instanceId(prismRoot(root->text()), path).isEmpty()) {
            QMessageBox::warning(&dialog, QObject::tr("Prism instance"), QObject::tr("Select a Fabric 1.21.11 instance folder directly inside the chosen Prism data folder's instances directory."));
            return;
        }
        instance->setText(path); save(); refresh();
    });
    QObject::connect(open, &QPushButton::clicked, &dialog, [&] { launch({}, false); });
    QObject::connect(import, &QPushButton::clicked, &dialog, [&] {
        if (prismRoot(root->text()).isEmpty()) return;
        const auto name = benchmark->isChecked() ? QString("Flower-Client-Benchmark-1.21.11.zip") : QString("Flower-Client-1.21.11.zip");
        QDir exportDir(QDir(APPLICATION->dataRoot()).filePath("prism-bridge"));
        if (!QDir().mkpath(exportDir.absolutePath())) return;
        QFile input(":/icons/sakura/packs/" + name);
        QSaveFile output(exportDir.filePath(name));
        if (!input.open(QIODevice::ReadOnly) || input.size() > 10*1024*1024 || !output.open(QIODevice::WriteOnly)) {
            QMessageBox::warning(&dialog, QObject::tr("Flower pack"), QObject::tr("Could not export the bundled pack."));
            return;
        }
        const auto bytes = input.readAll();
        if (input.error() != QFileDevice::NoError || output.write(bytes) != bytes.size() || !output.commit()) {
            QMessageBox::warning(&dialog, QObject::tr("Flower pack"), QObject::tr("Could not save the import archive."));
            return;
        }
        launch({"--import", exportDir.filePath(name)}, true);
    });
    QObject::connect(play, &QPushButton::clicked, &dialog, [&] {
        const auto id = instanceId(prismRoot(root->text()), instance->text());
        if (!id.isEmpty()) launch({"--launch=" + id}, true);
    });

    QTimer timer;
    timer.setInterval(3000);
    QObject::connect(&timer, &QTimer::timeout, &dialog, refresh);
    refresh(); timer.start(); dialog.exec(); timer.stop();
    save();
}
}
