// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#include <QFile>
#include <QFontDatabase>
#include <QImage>
#include <QPixmap>
#include <utility>
#include "utils/imageutils.h"
#include "utils/libreceliklog.h"
#include "textdocument.h"
#include "config.h"

QVariant PrintTextDocument::loadResource(int type, const QUrl& name)
{
    QVariant resource = QTextDocument::loadResource(type, name);
    if (type != QTextDocument::ImageResource || !resource.isValid())
        return resource;

    QImage image;
    if (resource.userType() == QMetaType::QImage)
        image = resource.value<QImage>();
    else if (resource.userType() == QMetaType::QPixmap)
        image = resource.value<QPixmap>().toImage();
    else if (resource.userType() == QMetaType::QByteArray)
        image = QImage::fromData(resource.toByteArray());
    if (image.isNull())
        return resource;

    image = librecelik::utils::untaggedSrgb(std::move(image));
    // The base class has already cached the tagged image; an added resource
    // is looked up first, so later lookups get this one.
    addResource(type, name, image);
    return image;
}

void TextDocument::print(QPrinter* printer) const
{
    qCDebug(lcPrinting) << "Printer page rect: " << printer->pageRect(QPrinter::Unit::Point).size();
    QMarginsF margins(15, 15, 15, 15);
    printer->setPageMargins(margins, QPageLayout::Millimeter);
    document.print(printer);
}

QString TextDocument::loadFile(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qCDebug(lcPrinting) << "File not opened in readonly:" << path;
        return {};
    }
    return file.readAll();
}

void TextDocument::setupDocument(const QString& htmlContent, const QString& cssPath)
{
    document.setPageSize(QPageSize::size(QPageSize::A4, QPageSize::Unit::Point));
    document.setHtml(htmlContent);
    document.setDefaultStyleSheet(loadFile(cssPath));

    QFont font = QFontDatabase::systemFont(QFontDatabase::GeneralFont);
    font.setPointSize(isMacOS() ? MACOS_FONTSIZE : LINUX_FONTSIZE);
    document.setDefaultFont(font);

    qCDebug(lcPrinting) << "Document page size: " << document.pageSize();
    qCDebug(lcPrinting) << "Page count: " << document.pageCount();
}

QString TextDocument::getPreparedValue(const QString& data) const
{
    const auto unavailable =
        qtTrId("lc-doc-unavailable"); // i18n-audit: ignore D1, PDF print formatter — fresh QTextDocument per print run
    return (data.isEmpty() || data == "01.01.0001") ? unavailable : data;
}

bool TextDocument::isMacOS()
{
    return LIBRECELIK_SYSTEM_NAME == MACOS;
}
