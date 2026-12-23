// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <QObject>
#include <QElapsedTimer>

namespace Flower {
class Sounds final : public QObject {
public:
    explicit Sounds(QObject* parent = nullptr);
protected:
    bool eventFilter(QObject* object, QEvent* event) override;
private:
    QElapsedTimer m_hoverClock;
};
}
