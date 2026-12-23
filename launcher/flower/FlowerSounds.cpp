// SPDX-License-Identifier: GPL-3.0-only
#include "FlowerSounds.h"
#include "Application.h"
#include "settings/SettingsObject.h"
#include <QAbstractButton>
#include <QApplication>
#include <QEvent>
#include <QFile>
#include <QMouseEvent>

#ifdef Q_OS_WIN
#include <windows.h>
#include <mmsystem.h>
#endif

namespace Flower {
Sounds::Sounds(QObject* parent) : QObject(parent) {
#ifdef Q_OS_WIN
    qApp->installEventFilter(this);
#endif
}

#ifdef Q_OS_WIN
static QByteArray readSound(const QString& name) {
    QFile file(name);
    if (!file.open(QIODevice::ReadOnly) || file.size() > 128*1024) return {};
    return file.readAll();
}
static void play(bool hover) {
    // The immutable buffers stay alive during asynchronous playback.
    static const auto hoverWave = readSound(":/icons/sakura/sounds/hover.wav");
    static const auto clickWave = readSound(":/icons/sakura/sounds/click.wav");
    const auto& wave = hover ? hoverWave : clickWave;
    if (!wave.isEmpty())
        PlaySoundA(wave.constData(), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT | (hover ? SND_NOSTOP : 0));
}
#endif

bool Sounds::eventFilter(QObject* object, QEvent* event) {
#ifdef Q_OS_WIN
    auto* button = qobject_cast<QAbstractButton*>(object);
    if (button && button->isEnabled() && button->isVisible() &&
        APPLICATION->settings()->get("ApplicationTheme").toString() == "sakura") {
        if (event->type() == QEvent::Enter && APPLICATION->settings()->get("FlowerHoverSound").toBool() &&
            (!m_hoverClock.isValid() || m_hoverClock.elapsed() >= 150)) {
            m_hoverClock.start();
            play(true);
        } else if (event->type() == QEvent::MouseButtonRelease &&
                   APPLICATION->settings()->get("FlowerClickSound").toBool()) {
            auto* mouse = static_cast<QMouseEvent*>(event);
            if (mouse->button() == Qt::LeftButton && button->isDown() &&
                button->rect().contains(mouse->position().toPoint()))
                play(false);
        }
    }
#endif
    return QObject::eventFilter(object, event);
}
}
