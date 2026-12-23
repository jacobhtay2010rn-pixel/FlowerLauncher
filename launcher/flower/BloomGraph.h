// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <QPainter>
#include <QPainterPath>
#include <QVector>
#include <QWidget>
#include <cmath>
#include <utility>
#include <QSizePolicy>

namespace Bloom {
struct Sample {
    double fps, p99Ms;
};

// Draw measured samples only. Each plot has an independent zero-based scale.
class Graph final : public QWidget {
public:
    explicit Graph(QWidget* parent = nullptr) : QWidget(parent) {
        setMinimumSize(280, 250);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setAccessibleName(tr("Recorded FPS and p99 frame-time graphs"));
    }
    void setSamples(QVector<Sample> samples) {
        m_samples = std::move(samples);
        update();
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const auto h = height() / 2.0;
        plot(p, QRectF(2, 2, width()-4, h-5), tr("Average FPS"), QColor("#eeabc7"), false);
        plot(p, QRectF(2, h+2, width()-4, h-5), tr("p99 frame time (ms)"), QColor("#b8a4e4"), true);
    }
private:
    QVector<Sample> m_samples;
    void plot(QPainter& p, QRectF area, const QString& name, QColor ink, bool frameTime) {
        p.setPen(QColor("#382d3b"));
        p.setBrush(QColor("#19161d"));
        p.drawRoundedRect(area, 9, 9);
        p.setPen(ink);
        p.drawText(area.adjusted(12, 8, -12, 0), Qt::AlignTop | Qt::AlignLeft, name);
        auto chart = area.adjusted(44, 32, -12, -17);
        if (chart.width() <= 0 || chart.height() <= 0) return;
        if (m_samples.isEmpty()) {
            p.setPen(QColor("#a69ba4"));
            p.drawText(chart, Qt::AlignCenter, tr("Waiting for recorded samples"));
            return;
        }
        const auto value = [frameTime](const Sample& s) { return frameTime ? s.p99Ms : s.fps; };
        double top = frameTime ? 1.0 : 10.0;
        for (const auto& s : m_samples) top = qMax(top, value(s) * 1.1);
        for (int i=0; i<=2; ++i) {
            const qreal y=chart.bottom()-chart.height()*i/2.0;
            p.setPen(QColor("#302a35"));
            p.drawLine(QPointF(chart.left(), y), QPointF(chart.right(), y));
            p.setPen(QColor("#b6a6b2"));
            p.drawText(QRectF(area.left()+4, y-9, 36, 18), Qt::AlignRight | Qt::AlignVCenter,
                QString::number(top*i/2.0, 'f', frameTime ? 1 : 0));
        }
        QPainterPath line;
        for (qsizetype i=0; i<m_samples.size(); ++i) {
            const qreal x=chart.left()+chart.width()*(m_samples.size()==1 ? 0.5 : double(i)/(m_samples.size()-1));
            const qreal y=chart.bottom()-chart.height()*value(m_samples[i])/top;
            if (i==0) line.moveTo(x,y); else line.lineTo(x,y);
        }
        p.setPen(QPen(ink, 2));
        p.setBrush(Qt::NoBrush);
        p.drawPath(line);
        p.setBrush(ink);
        p.drawEllipse(line.currentPosition(), 3, 3);
    }
};
}
