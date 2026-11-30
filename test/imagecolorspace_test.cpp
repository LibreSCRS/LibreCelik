// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

/// @file
/// @brief No image LibreCelik hands to Core Graphics carries an ICC colour
///        space tag.
///
/// Qt 6.11.0 on macOS releases the CGColorSpace it builds from an image's ICC
/// profile before CGImageCreate uses it, so any tagged image that reaches
/// QImage::toCGImage() is a use-after-free. macOS 27.2 traps on it: the window
/// icon crashed LibreCelik at start, and printing takes the same path. Every
/// case here is on the image the platform would receive.

#include "textdocument.h"
#include "utils/imageutils.h"

#include <QApplication>
#include <QBuffer>
#include <QByteArray>
#include <QColorSpace>
#include <QIcon>
#include <QImage>
#include <QPixmap>
#include <QTextDocument>
#include <QUrl>

#include <memory>

#include <gtest/gtest.h>

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

namespace {

using librecelik::utils::untaggedSrgb;

QImage solid(QColor colour, const QColorSpace& space)
{
    QImage image(4, 4, QImage::Format_RGB32);
    image.fill(colour);
    image.setColorSpace(space);
    return image;
}

QImage imageOf(const QVariant& resource)
{
    if (resource.userType() == QMetaType::QImage)
        return resource.value<QImage>();
    if (resource.userType() == QMetaType::QPixmap)
        return resource.value<QPixmap>().toImage();
    return {};
}

QByteArray pngBytes(const QImage& image)
{
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "PNG");
    return bytes;
}

class ProbeDocument : public TextDocument
{
public:
    explicit ProbeDocument(const QString& html)
    {
        setupDocument(html, QString());
    }
    QTextDocument& doc()
    {
        return document;
    }
};

const QString kBundledIccPath = QStringLiteral(":/images/transparent_1x20.png");
const QUrl kBundledIccPng(kBundledIccPath);

} // namespace

TEST(UntaggedSrgb, WideGamutPixelsAreConvertedThenUntagged)
{
    const QImage p3 = solid(QColor(200, 30, 60), QColorSpace(QColorSpace::DisplayP3));
    const QImage expected = p3.convertedToColorSpace(QColorSpace(QColorSpace::SRgb));
    ASSERT_NE(expected.pixel(0, 0), p3.pixel(0, 0)) << "precondition: P3 and sRGB pixels must differ";

    const QImage out = untaggedSrgb(p3);

    EXPECT_FALSE(out.colorSpace().isValid());
    EXPECT_EQ(out.pixel(0, 0), expected.pixel(0, 0));
}

TEST(UntaggedSrgb, SrgbPixelsStayAsTheyAre)
{
    const QImage srgb = solid(QColor(200, 30, 60), QColorSpace(QColorSpace::SRgb));

    const QImage out = untaggedSrgb(srgb);

    EXPECT_FALSE(out.colorSpace().isValid());
    EXPECT_EQ(out.pixel(0, 0), srgb.pixel(0, 0));
}

TEST(UntaggedSrgb, GrayModelImageIsConvertedNotDropped)
{
    QImage gray(4, 4, QImage::Format_Grayscale8);
    gray.fill(128);
    gray.setColorSpace(QColorSpace(QPointF(0.3127, 0.3290), QColorSpace::TransferFunction::Gamma, 1.8));
    ASSERT_EQ(gray.colorSpace().colorModel(), QColorSpace::ColorModel::Gray) << "precondition";

    const QImage out = untaggedSrgb(gray);

    EXPECT_FALSE(out.isNull());
    EXPECT_FALSE(out.colorSpace().isValid());
}

TEST(UntaggedSrgb, ApplicationIconCarriesNoColorSpace)
{
    const QString path = QStringLiteral(":/images/smartcard-id-512.png");
    ASSERT_TRUE(QImage(path).colorSpace().isValid()) << "precondition: the bundled icon embeds an ICC profile";

    const QIcon icon = librecelik::utils::untaggedIcon(path);

    ASSERT_FALSE(icon.isNull());
    EXPECT_FALSE(icon.pixmap(512, 512).toImage().colorSpace().isValid());
}

TEST(PrintDocumentImages, BundledImageIsUntagged)
{
    ASSERT_TRUE(QImage(kBundledIccPath).colorSpace().isValid()) << "precondition";
    ProbeDocument probe(QStringLiteral("<img src=\"%1\">").arg(kBundledIccPath));

    const QImage image = imageOf(probe.doc().resource(QTextDocument::ImageResource, kBundledIccPng));

    ASSERT_FALSE(image.isNull());
    EXPECT_FALSE(image.colorSpace().isValid());
}

TEST(PrintDocumentImages, DataUriPhotoIsUntagged)
{
    const QByteArray png = pngBytes(solid(QColor(200, 30, 60), QColorSpace(QColorSpace::DisplayP3)));
    ASSERT_TRUE(QImage::fromData(png).colorSpace().isValid()) << "precondition: the PNG must carry its profile";
    const QUrl url(QStringLiteral("data:image/png;base64,") + QString::fromLatin1(png.toBase64()));
    ProbeDocument probe(QStringLiteral("<img src=\"%1\">").arg(url.toString()));

    const QImage image = imageOf(probe.doc().resource(QTextDocument::ImageResource, url));

    ASSERT_FALSE(image.isNull());
    EXPECT_FALSE(image.colorSpace().isValid());
}

// QTextDocument::print() lays out a clone; the clone asks its parent for
// every image, so the parent's answer is what reaches the printer.
TEST(PrintDocumentImages, CloneMadeForPrintingGetsUntaggedImages)
{
    ProbeDocument probe(QStringLiteral("<img src=\"%1\">").arg(kBundledIccPath));
    std::unique_ptr<QTextDocument> clone(probe.doc().clone(&probe.doc()));

    const QImage image = imageOf(clone->resource(QTextDocument::ImageResource, kBundledIccPng));

    ASSERT_FALSE(image.isNull());
    EXPECT_FALSE(image.colorSpace().isValid());
}
