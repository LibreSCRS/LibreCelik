// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#pragma once

#include <QColorSpace>
#include <QIcon>
#include <QImage>
#include <QPixmap>
#include <QString>

namespace librecelik::utils {

// Returns the image with sRGB pixels and no colour space tag. Qt 6.11.0 on
// macOS frees the CGColorSpace it builds from an ICC tag before
// CGImageCreate uses it, so a tagged image handed to Core Graphics (the
// application icon, anything printed) is a use-after-free. Qt and Core
// Graphics both read an untagged image as sRGB, so converting first keeps
// the colours of any profile.
inline QImage untaggedSrgb(QImage image)
{
    if (!image.colorSpace().isValid())
        return image;
    const QColorSpace srgb(QColorSpace::SRgb);
    if (image.colorSpace() != srgb) {
        if (image.colorSpace().colorModel() != QColorSpace::ColorModel::Rgb)
            image = image.convertedToColorSpace(srgb, QImage::Format_ARGB32);
        else
            image.convertToColorSpace(srgb);
    }
    image.setColorSpace(QColorSpace());
    return image;
}

inline QIcon untaggedIcon(const QString& path)
{
    return QIcon(QPixmap::fromImage(untaggedSrgb(QImage(path))));
}

} // namespace librecelik::utils
