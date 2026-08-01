// SPDX-License-Identifier: GPL-2.0-only
// Copyright (C) 2023 Droidian Project
//
// Authors:
// Bardia Moshiri <fakeshell@bardia.tech>
// Erik Inkinen <erik.inkinen@gmail.com>
// Alexander Rutz <alex@familyrutz.com>

#include "thumbnailgenerator.h"

ThumbnailGenerator::ThumbnailGenerator(QObject *parent) : QObject(parent) {
    connect(&m_probe, &QVideoProbe::videoFrameProbed, this, &ThumbnailGenerator::processFrame);
    m_probe.setSource(&m_mediaPlayer);
}

void ThumbnailGenerator::setVideoSource(const QString &videoSource) {
    m_framesSeen = 0;
    m_mediaPlayer.setMedia(QUrl(videoSource));
    m_mediaPlayer.play();
}

QString ThumbnailGenerator::toQmlImage(const QImage &image) {
    QByteArray byteArray;
    QBuffer buffer(&byteArray);
    image.save(&buffer, "PNG");
    return QString("data:image/png;base64,") + QString(byteArray.toBase64());
}

void ThumbnailGenerator::processFrame(const QVideoFrame &frame) {
    if (frame.isValid()) {
        // r7: ilk kare(ler) siyah olabiliyor (kamera/encoder isinmasi) -> thumbnail
        // siyah cikiyordu. Biraz ileriden kare al: pozisyon >=500ms VEYA guvenlik
        // icin >=15 kare gorulunce. Yoksa erken kareyi atla, oynatma devam etsin.
        ++m_framesSeen;
        if (m_mediaPlayer.position() < 500 && m_framesSeen < 15) {
            return;
        }
        QVideoFrame cloneFrame(frame);
        // r7: eski kod manuel bits()+imageFormatFromPixelFormat kullaniyordu; decode
        // edilen kare YUV oldugunda imageFormatFromPixelFormat Format_Invalid donuyor
        // -> QImage bos/siyah. QVideoFrame::image() (capturefilter'in kullandigi, foto
        // renkli calisiyor) YUV->RGB donusumunu dogru yapar.
        QImage image = cloneFrame.image();
        if (!image.isNull()) {
            emit thumbnailGenerated(image);
            m_mediaPlayer.stop();
        }
    }
}
