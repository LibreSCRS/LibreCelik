// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#pragma once

#include <QPrinter>
#include <QTextDocument>
#include <QCoreApplication>

// The document every print report is laid out in. Each image it loads
// (bundled or a data: URI from the card) comes back without a colour space
// tag; see librecelik::utils::untaggedSrgb() for why printing needs that.
class PrintTextDocument : public QTextDocument
{
protected:
    QVariant loadResource(int type, const QUrl& name) override;
};

class TextDocument
{
    Q_DECLARE_TR_FUNCTIONS(TextDocument)

public:
    void print(QPrinter* printer) const;

protected:
    PrintTextDocument document;

    // Load an HTML template or CSS file from a Qt resource / filesystem path.
    static QString loadFile(const QString& path);

    // Set up the QTextDocument: page size, HTML content, stylesheet, font.
    // Call from subclass constructors after translate + prepare are done.
    void setupDocument(const QString& htmlContent, const QString& cssPath);

    QString getPreparedValue(const QString& data) const;

    static bool isMacOS();

    inline static const std::string MACOS = "Darwin";
    inline static const int MACOS_FONTSIZE = 12;
    inline static const int LINUX_FONTSIZE = 8;
};
