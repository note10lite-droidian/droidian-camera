// SPDX-License-Identifier: GPL-2.0-only
// Copyright (C) 2023 Droidian Project
//
// Authors:
// Bardia Moshiri <fakeshell@bardia.tech>
// Erik Inkinen <erik.inkinen@gmail.com>
// Alexander Rutz <alex@familyrutz.com>

#include "capturefilter.h"
#include <QDir>
#include <QStandardPaths>
#include <QDateTime>
#include <QStandardPaths>
#include <QCoreApplication>
#include <QTransform>

QVideoFrame MyFilterRunnable::run(QVideoFrame *input, const QVideoSurfaceFormat &surfaceFormat, RunFlags flags) {
    Q_UNUSED(surfaceFormat);
    Q_UNUSED(flags);

    if (*m_capture) {
        QString picturesLocation = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
        QDir photoDir(picturesLocation);

        if (!photoDir.exists("droidian-camera")) {
            photoDir.mkdir("droidian-camera");
        }

        photoDir.cd("droidian-camera");

        QString filename = "image" + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmsszzz") + ".jpg";

        // r7: yakalanan kareyi cihaz yonelimine gore dondur (preview ile ayni aci),
        // boylece yatayda cekilen foto wide/landscape kaydolur, portrait kalmaz.
        // Preview'deki VideoOutput.orientation yalnizca goruntuleme; kareye
        // gomulmuyordu -> foto hep portrait cikiyordu.
        QImage image = input->image();
        if (m_rotation && *m_rotation != 0) {
            image = image.transformed(QTransform().rotate(*m_rotation), Qt::SmoothTransformation);
        }
        image.save(photoDir.filePath(filename));

        *m_capture = false;
    }

    return *input;
}

CaptureFilter::CaptureFilter() : m_capture(false), m_rotation(0) {}

QVideoFilterRunnable *CaptureFilter::createFilterRunnable() {
    return new MyFilterRunnable(&m_capture, &m_rotation);
}

void CaptureFilter::capture() {
    m_capture = true;
}
