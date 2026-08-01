// SPDX-License-Identifier: GPL-2.0-only
// Copyright (C) 2023 Droidian Project
//
// Authors:
// Bardia Moshiri <fakeshell@bardia.tech>
// Erik Inkinen <erik.inkinen@gmail.com>
// Alexander Rutz <alex@familyrutz.com>

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QAbstractVideoFilter>
#include <QVideoFilterRunnable>

class MyFilter;
class MyFilterRunnable : public QVideoFilterRunnable {
public:
    // r7: m_rotation, yakalanan kareyi cihaz yonelimine gore dondurmek icin
    // (preview VideoOutput.orientation yalnizca goruntuleme; kareye gomulmuyordu,
    // bu yuzden yatayda cekilen foto portrait kaliyordu).
    MyFilterRunnable(bool *capture, int *rotation) : m_capture(capture), m_rotation(rotation) {}
    QVideoFrame run(QVideoFrame *input, const QVideoSurfaceFormat &surfaceFormat, RunFlags flags);
private:
    bool *m_capture;
    int *m_rotation;
};

class CaptureFilter : public QAbstractVideoFilter {
    Q_OBJECT
    // r7: QML'den ayni yonelim degeriyle beslenir (OrientationSensor koduna gore).
    Q_PROPERTY(int rotation MEMBER m_rotation)
public:
    CaptureFilter();
    QVideoFilterRunnable *createFilterRunnable();
    Q_INVOKABLE void capture();
signals:
    void finished(QObject *result);
private:
    bool m_capture;
    int m_rotation;
};
