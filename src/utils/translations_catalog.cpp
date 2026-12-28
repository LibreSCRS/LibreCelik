// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

// This file exists solely to provide //% source-text comments for lupdate.
// It registers the English source strings for all qtTrId() IDs used in the
// project so that lupdate can populate <source> in the .ts files without
// clearing existing translations.
//
// The function is never called at runtime; it is compiled away by the
// optimiser. When adding a new qtTrId("lc-xxx") call anywhere in the project,
// add the corresponding QT_TRID_NOOP entry here so lupdate keeps working.

#include <QtCore/qglobal.h>
// qttranslation.h was introduced in Qt 6.5; use QCoreApplication as fallback.
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
#include <QtCore/qttranslation.h>
#else
#include <QtCore/QCoreApplication>
#endif

// QT_TRID_NOOP(id) expands to the bare string literal `id`, so every statement
// inside this function is an unused-value expression by design.
QT_WARNING_PUSH
QT_WARNING_DISABLE_CLANG("-Wunused-value")
QT_WARNING_DISABLE_GCC("-Wunused-value")

[[maybe_unused]] static void _translationsCatalog()
{
    // --- main window ---
    //% "<b>LibreCelik</b> :: Version %1 :: <a href=\"https://www.gnu.org/licenses/gpl-3.0.html\">GPL-3.0-or-later</a>
    //:: <a href=\"https://github.com/LibreSCRS/LibreCelik\">github.com/LibreSCRS/LibreCelik</a>"
    QT_TRID_NOOP("lc-main-about-librecelik");
    //% "Card in reader is not supported."
    QT_TRID_NOOP("lc-reader-unsupported-card");
    //% "Card type %1 is not supported (no driver match)."
    QT_TRID_NOOP("lc-reader-unsupported-card-with-atr");
    //% "In reader: %1"
    QT_TRID_NOOP("lc-card-unsupported-reader");
    //% "Card reader"
    QT_TRID_NOOP("lc-reader-unnamed");
    //% "The card was not read"
    QT_TRID_NOOP("lc-card-retry-title");
    //% "Read the card again"
    QT_TRID_NOOP("lc-card-retry-button");
    //% "If the document has a second interface, try that one: a contact reader for its chip, or a contactless reader."
    QT_TRID_NOOP("lc-card-unsupported-interface-hint");
    //% "Reading card..."
    QT_TRID_NOOP("lc-reading-card");
    //% "Confirm the card access number in the system dialog to continue reading this card."
    QT_TRID_NOOP("lc-agent-awaiting-preauth");

    // --- guided agent-presence panel ---
    //% "The LibreSCRS card agent is not installed."
    QT_TRID_NOOP("lc-agent-state-missing");
    //% "LibreCelik reads cards through the card agent. Install it for your system, then try again."
    QT_TRID_NOOP("lc-agent-state-missing-hint");
    //% "The LibreSCRS card agent is not responding."
    QT_TRID_NOOP("lc-agent-state-unavailable");
    //% "Try again"
    QT_TRID_NOOP("lc-agent-state-retry");
    //% "How to install the card agent"
    QT_TRID_NOOP("lc-agent-state-install-help");
    //% "Starting LibreMac…"
    QT_TRID_NOOP("lc-agent-guidance-starting");
    //% "Install LibreSCRS for macOS: drag LibreMac and LibreCelik from the same disk image into Applications."
    QT_TRID_NOOP("lc-agent-guidance-not-installed");
    //% "Move LibreMac and LibreCelik into Applications, then open LibreCelik again."
    QT_TRID_NOOP("lc-agent-guidance-not-in-applications");
    //% "LibreMac did not start the card agent."
    QT_TRID_NOOP("lc-agent-guidance-still-missing");
    //% "Open LibreMac and allow it to run in the background (System Settings → General → Login Items), then try again."
    QT_TRID_NOOP("lc-agent-guidance-still-missing-hint");
    //% "Agent: %1"
    QT_TRID_NOOP("lc-main-about-agent");
    //% "♥ Support this project — <a href=\"https://librescrs.github.io/donate\">librescrs.github.io/donate</a>"
    QT_TRID_NOOP("lc-main-about-donate");

    // --- about dialog ---
    //% "Libre Čelik"
    QT_TRID_NOOP("lc-about-app-name");
    //% "Open-source smart card reader and digital signing tool"
    QT_TRID_NOOP("lc-about-description");
    //% "Copyright (c) 2024-present hirashix0"
    QT_TRID_NOOP("lc-about-copyright");
    //% "If you find this software useful, please consider supporting its development"
    QT_TRID_NOOP("lc-about-donate-motivation");
    //% "♥ Donate"
    QT_TRID_NOOP("lc-about-donate-button");
    //% "Authors"
    QT_TRID_NOOP("lc-about-credits-authors");
    //% "Author & Maintainer"
    QT_TRID_NOOP("lc-about-credits-role-maintainer");
    //% "GNU General Public License v3.0 or later"
    QT_TRID_NOOP("lc-about-license-gpl");
    //% "GNU Lesser General Public License v2.1 or later"
    QT_TRID_NOOP("lc-about-license-lgpl");
    //% "Apache License 2.0"
    QT_TRID_NOOP("lc-about-license-apache");
    //% "GNU Lesser General Public License v3.0 — dynamically linked"
    QT_TRID_NOOP("lc-about-license-qt");
    //% "curl license (MIT/X derivate)"
    QT_TRID_NOOP("lc-about-license-curl");
    //% "MIT License"
    QT_TRID_NOOP("lc-about-license-libxml2");
    //% "Full third-party notices"
    QT_TRID_NOOP("lc-about-full-notices");
    // lupdate //% markers must stay single-line; clang-format would wrap them.
    // clang-format off
    //% "The complete corresponding source code for LibreCelik, the bundled LibreAgent client library and the bundled LGPL/GPL third-party libraries (Qt, GnuTLS, GLib, libidn2 and others) is publicly available at <a href=\"https://github.com/LibreSCRS/LibreAgent\">github.com/LibreSCRS/LibreAgent</a> and <a href=\"https://github.com/LibreSCRS/LibreCelik\">github.com/LibreSCRS/LibreCelik</a>, or on request. This offer is valid for as long as we distribute this software."
    // clang-format on
    QT_TRID_NOOP("lc-about-source-offer");
    //% "About"
    QT_TRID_NOOP("lc-about-tab-about");
    //% "Credits"
    QT_TRID_NOOP("lc-about-tab-credits");
    //% "License"
    QT_TRID_NOOP("lc-about-tab-license");
    //% "GitHub"
    QT_TRID_NOOP("lc-about-link-github");
    //% "Website"
    QT_TRID_NOOP("lc-about-link-website");
    //% "Version %1"
    QT_TRID_NOOP("lc-about-version");

    // --- generic ---
    //% "Unavailable"
    QT_TRID_NOOP("lc-doc-unavailable");

    // --- eID print document field labels ---
    //% "ELECTRONIC ID CARD READER: DATA PRINTING"
    QT_TRID_NOOP("lc-eid-doc-title");
    //% "Identity Card for Foreigners"
    QT_TRID_NOOP("lc-eid-doc-title-foreigner");
    //% "Residence Permit"
    QT_TRID_NOOP("lc-eid-doc-title-residence-permit");
    //% "Official Service ID"
    QT_TRID_NOOP("lc-eid-doc-title-service-id");
    //% "Foreigner id"
    QT_TRID_NOOP("lc-eid-doc-foreigner-id");
    //% "Printing date"
    QT_TRID_NOOP("lc-eid-doc-printing-date");
    //% "Foreigner Data"
    QT_TRID_NOOP("lc-eid-foreigner-data");
    //% "Citizen Data"
    QT_TRID_NOOP("lc-eid-citizen-data");
    //% "Surname"
    QT_TRID_NOOP("lc-eid-doc-surname");
    //% "Name"
    QT_TRID_NOOP("lc-eid-doc-name");
    //% "Parent name"
    QT_TRID_NOOP("lc-eid-doc-parent-name");
    //% "Nationality"
    QT_TRID_NOOP("lc-eid-doc-nationality");
    //% "Date of birth"
    QT_TRID_NOOP("lc-eid-doc-date-birth");
    //% "Place of birth"
    QT_TRID_NOOP("lc-eid-doc-place-birth");
    //% "Status of foreigner"
    QT_TRID_NOOP("lc-eid-doc-foreigner-status");
    //% "Date of address change"
    QT_TRID_NOOP("lc-eid-doc-address-change-date");
    //% "Gender"
    QT_TRID_NOOP("lc-eid-doc-gender");
    //% "Document data"
    QT_TRID_NOOP("lc-eid-doc-document-data");
    //% "Document issuer"
    QT_TRID_NOOP("lc-eid-doc-issuer");
    //% "Document number"
    QT_TRID_NOOP("lc-eid-doc-number");
    //% "Date of issuance"
    QT_TRID_NOOP("lc-eid-doc-issuance-date");
    //% "Valid to"
    QT_TRID_NOOP("lc-eid-doc-valid-to");

    // --- eID UI labels ---
    //% "Certificates"
    QT_TRID_NOOP("lc-eid-tree-certificates");
    //% "PIN"
    QT_TRID_NOOP("lc-eid-tree-pin");
    //% "Serbian eID"
    QT_TRID_NOOP("lc-eid-title-serbian");
    //% "Serbian eID"
    QT_TRID_NOOP("lc-eid-title");
    //% "JMBG"
    QT_TRID_NOOP("lc-eid-label-jmbg");
    //% "EBS"
    QT_TRID_NOOP("lc-eid-label-ebs");
    //% "Address"
    QT_TRID_NOOP("lc-eid-label-address");
    //% "Address"
    QT_TRID_NOOP("lc-eid-label-address-foreigner");
    //% "Given Name"
    QT_TRID_NOOP("lc-eid-label-given-name");
    //% "Surname"
    QT_TRID_NOOP("lc-eid-label-surname");
    //% "Date of Birth"
    QT_TRID_NOOP("lc-eid-label-date-of-birth");
    //% "Sex"
    QT_TRID_NOOP("lc-eid-label-sex");
    //% "Nationality"
    QT_TRID_NOOP("lc-eid-label-nationality");
    //% "Place of Birth"
    QT_TRID_NOOP("lc-eid-label-place-of-birth");
    //% "Parent Name"
    QT_TRID_NOOP("lc-eid-label-parent-name");
    //% "Date of Address Change"
    QT_TRID_NOOP("lc-eid-label-address-date");
    //% "Document Type"
    QT_TRID_NOOP("lc-eid-label-document-type");
    //% "Document Serial Number"
    QT_TRID_NOOP("lc-eid-label-document-serial-number");
    //% "Document"
    QT_TRID_NOOP("lc-eid-label-document");
    //% "Issuing Authority"
    QT_TRID_NOOP("lc-eid-label-issuing-authority");
    //% "Document Reg. No."
    QT_TRID_NOOP("lc-eid-label-doc-reg-no");
    //% "Issuing Date"
    QT_TRID_NOOP("lc-eid-label-issuing-date");
    //% "Expiry Date"
    QT_TRID_NOOP("lc-eid-label-expiry-date");
    //% "Document Name"
    QT_TRID_NOOP("lc-eid-label-document-name");
    //% "Purpose of Stay"
    QT_TRID_NOOP("lc-eid-label-purpose-of-stay");
    //% "Note"
    QT_TRID_NOOP("lc-eid-label-note");
    //% "Card Number"
    QT_TRID_NOOP("lc-eid-label-card-number");
    //% "Blood Group"
    QT_TRID_NOOP("lc-eid-label-blood-group");
    //% "Status"
    QT_TRID_NOOP("lc-eid-label-status");
    //% "Badge Number"
    QT_TRID_NOOP("lc-eid-label-badge-number");
    //% "Rank"
    QT_TRID_NOOP("lc-eid-label-rank");
    //% "Organisational Unit"
    QT_TRID_NOOP("lc-eid-label-organisational-unit");
    //% "Position"
    QT_TRID_NOOP("lc-eid-label-position");
    //% "Service Address"
    QT_TRID_NOOP("lc-eid-label-service-address");
    //% "Service"
    QT_TRID_NOOP("lc-eid-service-title");
    //% "Document Name"
    QT_TRID_NOOP("lc-eid-doc-document-name");
    //% "Purpose of Stay"
    QT_TRID_NOOP("lc-eid-doc-purpose-of-stay");
    //% "Note"
    QT_TRID_NOOP("lc-eid-doc-note");
    //% "Card Number"
    QT_TRID_NOOP("lc-eid-doc-card-number");
    //% "Blood Group"
    QT_TRID_NOOP("lc-eid-doc-blood-group");
    //% "Status"
    QT_TRID_NOOP("lc-eid-doc-status");
    //% "Badge Number"
    QT_TRID_NOOP("lc-eid-doc-badge-number");
    //% "Rank"
    QT_TRID_NOOP("lc-eid-doc-rank");
    //% "Organisational Unit"
    QT_TRID_NOOP("lc-eid-doc-organisational-unit");
    //% "Position"
    QT_TRID_NOOP("lc-eid-doc-position");
    //% "Service Address"
    QT_TRID_NOOP("lc-eid-doc-service-address");
    //% "Card Certificate"
    QT_TRID_NOOP("lc-eid-label-card-verification");
    //% "Fixed Data"
    QT_TRID_NOOP("lc-eid-label-fixed-verification");
    //% "Variable Data"
    QT_TRID_NOOP("lc-eid-label-variable-verification");
    //% "BLOCKED"
    QT_TRID_NOOP("lc-eid-pin-blocked");
    //% "Attempts: %1"
    QT_TRID_NOOP("lc-eid-pin-tries-remaining");
    //% "Attempts: %1 of %2"
    QT_TRID_NOOP("lc-eid-pin-tries-remaining-of");
    //% "Uses: %1"
    QT_TRID_NOOP("lc-eid-pin-uses-remaining");
    //% "Uses: %1 of %2"
    QT_TRID_NOOP("lc-eid-pin-uses-remaining-of");
    //% "Unblocks: %1"
    QT_TRID_NOOP("lc-eid-pin-unblocks-remaining");
    //% "Change required"
    QT_TRID_NOOP("lc-eid-pin-needs-change");
    //% "?"
    QT_TRID_NOOP("lc-eid-pin-unknown");
    //% "View Certificate"
    QT_TRID_NOOP("lc-eid-menu-view-cert");
    //% "Change PIN"
    QT_TRID_NOOP("lc-eid-menu-change-pin");
    //% "Initialize PIN"
    QT_TRID_NOOP("lc-eid-menu-initialize-pin");
    //% "Transport PIN (not initialized)"
    QT_TRID_NOOP("lc-eid-pin-transport");
    //% "Print Document"
    QT_TRID_NOOP("lc-eid-print-title");
    //% "Status of Foreigner"
    QT_TRID_NOOP("lc-eid-label-status-of-foreigner");

    // --- Change PIN dialog ---
    //% "Initialize %1"
    QT_TRID_NOOP("lc-changepin-initialize-title");
    //% "Change %1"
    QT_TRID_NOOP("lc-changepin-change-title");
    //% "PIN retries remaining: %1"
    QT_TRID_NOOP("lc-changepin-retries-remaining");
    //% "PIN is blocked!"
    QT_TRID_NOOP("lc-changepin-blocked");

    // --- credential dialog (agent prompter collects every secret) ---
    //% "The system dialog will ask for your current and new codes."
    QT_TRID_NOOP("lc-pin-prompter-hint");
    //% "User PIN"
    QT_TRID_NOOP("lc-pin-kind-user");
    //% "Signing PIN"
    QT_TRID_NOOP("lc-pin-kind-sign");
    //% "PUK"
    QT_TRID_NOOP("lc-pin-kind-puk");
    //% "Card access number"
    QT_TRID_NOOP("lc-pin-kind-can");
    //% "Change"
    QT_TRID_NOOP("lc-pin-verb-change");
    //% "Unblock"
    QT_TRID_NOOP("lc-pin-verb-unblock");
    //% "Activate"
    QT_TRID_NOOP("lc-pin-verb-activate");
    //% "Also activate the signing key"
    QT_TRID_NOOP("lc-pin-activate-key-check");
    //% "Also activate the key “%1”"
    QT_TRID_NOOP("lc-pin-activate-named-key-check");
    //% "Activate the key “%1”"
    QT_TRID_NOOP("lc-pin-verb-activate-key");
    //% "Activate the signing key"
    QT_TRID_NOOP("lc-pin-verb-activate-signing-key");
    // Holder guidance the agent addresses by KEY. LC translates the keys this
    // build knows and passes the agent's own authored fallback through for the
    // ones it does not — the vocabulary is the agent's and grows on its own.
    //% "Unblocking is done by the issuer."
    QT_TRID_NOOP("lc-pin-guidance-blocked-issuer");
    //% "The signing key is activated by the issuer."
    QT_TRID_NOOP("lc-pin-guidance-key-activation-issuer");

    // --- Certificate viewer ---
    //% "Field"
    QT_TRID_NOOP("lc-cert-tree-field");
    //% "Value"
    QT_TRID_NOOP("lc-cert-tree-value");
    //% "Version"
    QT_TRID_NOOP("lc-cert-field-version");
    //% "Serial Number"
    QT_TRID_NOOP("lc-cert-field-serial-number");
    //% "Signature Algorithm"
    QT_TRID_NOOP("lc-cert-field-signature-algo");
    //% "Issuer"
    QT_TRID_NOOP("lc-cert-field-issuer");
    //% "Validity"
    QT_TRID_NOOP("lc-cert-field-validity");
    //% "Not Before"
    QT_TRID_NOOP("lc-cert-field-not-before");
    //% "Not After"
    QT_TRID_NOOP("lc-cert-field-not-after");
    //% "Subject"
    QT_TRID_NOOP("lc-cert-field-subject");
    //% "Public Key Info"
    QT_TRID_NOOP("lc-cert-field-public-key-info");
    //% "Algorithm"
    QT_TRID_NOOP("lc-cert-field-algorithm");
    //% "Key Size"
    QT_TRID_NOOP("lc-cert-field-key-size");
    //% "Extensions"
    QT_TRID_NOOP("lc-cert-field-extensions");
    //% " (Critical)"
    QT_TRID_NOOP("lc-cert-extension-critical");
    //% "Unknown"
    QT_TRID_NOOP("lc-cert-unknown");
    //% "Unknown"
    QT_TRID_NOOP("lc-cert-algorithm-unknown");

    // A certificate in a list to choose from: what it is for, then who issued
    // it and until when it is valid.
    //% "Qualified electronic signature"
    QT_TRID_NOOP("lc-cert-purpose-qualified-signature");
    //% "Signature"
    QT_TRID_NOOP("lc-cert-purpose-signature");
    //% "Authentication"
    QT_TRID_NOOP("lc-cert-purpose-authentication");
    //% "issuer: %1"
    QT_TRID_NOOP("lc-cert-row-issuer");
    //% "valid until %1"
    QT_TRID_NOOP("lc-cert-row-valid-until");

    // Certificate security-status tokens. The vocabulary is the agent's and
    // grows independently of this build; a token named here renders LC's copy,
    // any other one is displayed verbatim.
    //% "Trusted"
    QT_TRID_NOOP("lc-cert-status-trusted");
    //% "Root certificate is not trusted"
    QT_TRID_NOOP("lc-cert-status-untrusted-root");
    //% "Certificate chain is broken"
    QT_TRID_NOOP("lc-cert-status-broken-chain");
    //% "Certificate is invalid"
    QT_TRID_NOOP("lc-cert-status-invalid");
    //% "Certificate has expired"
    QT_TRID_NOOP("lc-cert-status-expired");
    //% "Certificate was revoked"
    QT_TRID_NOOP("lc-cert-status-revoked");
    //% "Not verified (offline)"
    QT_TRID_NOOP("lc-cert-status-offline-unverified");

    //% "Certificate Viewer"
    QT_TRID_NOOP("lc-cert-dialog-title");
    //% "Export…"
    QT_TRID_NOOP("lc-cert-export-button");
    //% "Save Certificate"
    QT_TRID_NOOP("lc-cert-export-save-title");
    //% "Certificate files (*.cer *.der)"
    QT_TRID_NOOP("lc-cert-export-filter");
    //% "The certificate file could not be saved."
    QT_TRID_NOOP("lc-cert-export-failed");

    // --- Certificate verification results ---
    // The chain verdict itself is the agent's and renders through the
    // lc-cert-status-* vocabulary above; what is left here is the one thing
    // that vocabulary cannot say — that the agent reported no verdict at all.
    //% "Trust unknown"
    QT_TRID_NOOP("lc-cert-verify-trust-unknown");
    //% "Unparseable certificate"
    QT_TRID_NOOP("lc-cert-parse-error");

    // --- Certificate KeyUsage / ExtendedKeyUsage / GeneralName labels ---
    //% "Certificate Sign"
    QT_TRID_NOOP("lc-cert-ku-key-cert-sign");
    //% "CRL Sign"
    QT_TRID_NOOP("lc-cert-ku-crl-sign");
    //% "Encipher Only"
    QT_TRID_NOOP("lc-cert-ku-encipher-only");
    //% "Decipher Only"
    QT_TRID_NOOP("lc-cert-ku-decipher-only");
    //% "Email"
    QT_TRID_NOOP("lc-cert-gn-rfc822");
    //% "DNS"
    QT_TRID_NOOP("lc-cert-gn-dns");
    //% "URI"
    QT_TRID_NOOP("lc-cert-gn-uri");
    //% "IP"
    QT_TRID_NOOP("lc-cert-gn-ip");
    //% "Directory"
    QT_TRID_NOOP("lc-cert-gn-directory");
    //% "Registered ID"
    QT_TRID_NOOP("lc-cert-gn-registered-id");
    //% "Other Name"
    QT_TRID_NOOP("lc-cert-gn-other");
    //% "X.400 Address"
    QT_TRID_NOOP("lc-cert-gn-x400");
    //% "EDI Party Name"
    QT_TRID_NOOP("lc-cert-gn-edi");

    // --- Error messages ---

    // --- eMRTD ---

    // --- Health insurance card ---
    //% "Health Insurance Card"
    QT_TRID_NOOP("lc-health-title");
    //% "Print Document"
    QT_TRID_NOOP("lc-health-print-title");
    //% "HEALTH INSURANCE CARD READER: DATA PRINTING"
    QT_TRID_NOOP("lc-health-doc-title");
    //% "Printing date"
    QT_TRID_NOOP("lc-health-doc-printing-date");
    //% "Personal Data"
    QT_TRID_NOOP("lc-health-section-personal");
    //% "Insurance Data"
    QT_TRID_NOOP("lc-health-section-insurance");
    //% "Address"
    QT_TRID_NOOP("lc-health-section-address");
    //% "Insurance Carrier Data"
    QT_TRID_NOOP("lc-health-section-carrier");
    //% "Employer / Taxpayer"
    QT_TRID_NOOP("lc-health-section-taxpayer");
    //% "Name"
    QT_TRID_NOOP("lc-health-label-given-name");
    //% "Surname"
    QT_TRID_NOOP("lc-health-label-family-name");
    //% "Parent name"
    QT_TRID_NOOP("lc-health-label-parent-name");
    //% "Date of birth"
    QT_TRID_NOOP("lc-health-label-dob");
    //% "Gender"
    QT_TRID_NOOP("lc-health-label-gender");
    //% "Personal number (JMBG)"
    QT_TRID_NOOP("lc-health-label-jmbg");
    //% "Insurant number (LBO)"
    QT_TRID_NOOP("lc-health-label-lbo");
    //% "Insurer"
    QT_TRID_NOOP("lc-health-label-insurer");
    //% "Insurer ID"
    QT_TRID_NOOP("lc-health-label-insurer-id");
    //% "Card ID"
    QT_TRID_NOOP("lc-health-label-card-id");
    //% "Issue date"
    QT_TRID_NOOP("lc-health-label-issue-date");
    //% "Expiry date"
    QT_TRID_NOOP("lc-health-label-expiry");
    //% "Valid until"
    QT_TRID_NOOP("lc-health-label-valid-until");
    //% "Permanently valid"
    QT_TRID_NOOP("lc-health-label-permanently");
    //% "Street"
    QT_TRID_NOOP("lc-health-label-street");
    //% "Number"
    QT_TRID_NOOP("lc-health-label-number");
    //% "Apartment"
    QT_TRID_NOOP("lc-health-label-apartment");
    //% "Place"
    QT_TRID_NOOP("lc-health-label-place");
    //% "Municipality"
    QT_TRID_NOOP("lc-health-label-municipality");
    //% "Country"
    QT_TRID_NOOP("lc-health-label-country");
    //% "Carrier name"
    QT_TRID_NOOP("lc-health-label-carrier-name");
    //% "Carrier surname"
    QT_TRID_NOOP("lc-health-label-carrier-family-name");
    //% "Relationship"
    QT_TRID_NOOP("lc-health-label-carrier-relation");
    //% "Carrier ID"
    QT_TRID_NOOP("lc-health-label-carrier-id");
    //% "Carrier LBO"
    QT_TRID_NOOP("lc-health-label-carrier-lbo");
    //% "Employer name"
    QT_TRID_NOOP("lc-health-label-taxpayer-name");
    //% "Employer ID (PIB)"
    QT_TRID_NOOP("lc-health-label-taxpayer-id");
    //% "Employer residence"
    QT_TRID_NOOP("lc-health-label-taxpayer-res");
    //% "Activity code"
    QT_TRID_NOOP("lc-health-label-taxpayer-act");
    //% "Insurance basis"
    QT_TRID_NOOP("lc-health-label-insurance-basis");
    //% "Insurance description"
    QT_TRID_NOOP("lc-health-label-insurance-desc");
    //% "Insurance start"
    QT_TRID_NOOP("lc-health-label-insurance-start");
    //% "Family member"
    QT_TRID_NOOP("lc-health-label-family-member");
    //% "Yes"
    QT_TRID_NOOP("lc-health-val-yes");
    //% "No"
    QT_TRID_NOOP("lc-health-val-no");

    // --- Token section (shared by eID, Health, etc.) ---
    //% "Smart Card Token"
    QT_TRID_NOOP("lc-token-widget-title");
    //% "Token"
    QT_TRID_NOOP("lc-token-title");
    //% "Label"
    QT_TRID_NOOP("lc-pki-token-label");
    //% "Serial Number"
    QT_TRID_NOOP("lc-pki-token-serial");
    //% "Manufacturer"
    QT_TRID_NOOP("lc-pki-token-manufacturer");
    // Tree column headers
    //% "Object"
    QT_TRID_NOOP("lc-token-col-object");
    //% "Details"
    QT_TRID_NOOP("lc-token-col-details");
    // Key properties
    //% "Algorithm"
    QT_TRID_NOOP("lc-token-key-algorithm");
    //% "Key usage"
    QT_TRID_NOOP("lc-token-key-usage");
    //% "Valid"
    QT_TRID_NOOP("lc-token-key-valid");
    //% "Private key"
    QT_TRID_NOOP("lc-token-key-private-key");
    //% "View only — does not match the key on the card"
    QT_TRID_NOOP("lc-token-key-mismatch");
    // Key usage flags
    //% "Digital Signature"
    QT_TRID_NOOP("lc-token-ku-digital-signature");
    //% "Non-Repudiation"
    QT_TRID_NOOP("lc-token-ku-non-repudiation");
    //% "Key Encipherment"
    QT_TRID_NOOP("lc-token-ku-key-encipherment");
    //% "Data Encipherment"
    QT_TRID_NOOP("lc-token-ku-data-encipherment");
    //% "Key Agreement"
    QT_TRID_NOOP("lc-token-ku-key-agreement");

    // --- Shared UI ---
    //% "Print"
    QT_TRID_NOOP("lc-print-tooltip");

    // --- EU VRC (Vehicle Registration Certificate) ---
    //% "Vehicle Registration"
    QT_TRID_NOOP("lc-euvrc-title");
    //% "Print Document"
    QT_TRID_NOOP("lc-euvrc-print-title");
    //% "Registration"
    QT_TRID_NOOP("lc-euvrc-section-registration");
    //% "Vehicle"
    QT_TRID_NOOP("lc-euvrc-section-vehicle");
    //% "Engine & Technical"
    QT_TRID_NOOP("lc-euvrc-section-engine");
    //% "Holder"
    QT_TRID_NOOP("lc-euvrc-section-holder");
    //% "User"
    QT_TRID_NOOP("lc-euvrc-section-user");
    //% "National Extensions"
    QT_TRID_NOOP("lc-euvrc-section-national");
    //% "Owner"
    QT_TRID_NOOP("lc-euvrc-section-owner");
    //% "Surname or business name (C.2)"
    QT_TRID_NOOP("lc-euvrc-owner-name");

    // --- EU VRC header fields ---
    //% "Registration (A)"
    QT_TRID_NOOP("lc-euvrc-hdr-registration");
    //% "Make (D.1)"
    QT_TRID_NOOP("lc-euvrc-hdr-make");
    //% "Member State"
    QT_TRID_NOOP("lc-euvrc-hdr-member-state");
    //% "Valid to (H)"
    QT_TRID_NOOP("lc-euvrc-hdr-valid-to");

    // --- EU VRC registration field labels ---
    //% "Registration number (A)"
    QT_TRID_NOOP("lc-euvrc-reg-number");
    //% "Date of first registration (B)"
    QT_TRID_NOOP("lc-euvrc-reg-first-date");
    //% "Registration date (I)"
    QT_TRID_NOOP("lc-euvrc-reg-date");
    //% "Expiry date (H)"
    QT_TRID_NOOP("lc-euvrc-reg-expiry");
    //% "Document number"
    QT_TRID_NOOP("lc-euvrc-reg-doc-number");
    //% "Issuing authority"
    QT_TRID_NOOP("lc-euvrc-reg-issuing-auth");
    //% "Competent authority"
    QT_TRID_NOOP("lc-euvrc-reg-competent-auth");
    //% "Member state"
    QT_TRID_NOOP("lc-euvrc-reg-member-state");
    //% "Type approval number (K)"
    QT_TRID_NOOP("lc-euvrc-reg-type-approval");
    //% "Ownership status (C.4)"
    QT_TRID_NOOP("lc-euvrc-reg-ownership-status");
    //% "Previous document"
    QT_TRID_NOOP("lc-euvrc-reg-previous-document");

    // --- EU VRC vehicle field labels ---
    //% "Make (D.1)"
    QT_TRID_NOOP("lc-euvrc-veh-make");
    //% "Type (D.2)"
    QT_TRID_NOOP("lc-euvrc-veh-type");
    //% "Commercial description (D.3)"
    QT_TRID_NOOP("lc-euvrc-veh-commercial-desc");
    //% "VIN (E)"
    QT_TRID_NOOP("lc-euvrc-veh-vin");
    //% "Category (J)"
    QT_TRID_NOOP("lc-euvrc-veh-category");
    //% "Colour (R)"
    QT_TRID_NOOP("lc-euvrc-veh-colour");
    //% "Maximum speed (T)"
    QT_TRID_NOOP("lc-euvrc-veh-max-speed");

    // --- EU VRC engine & technical field labels ---
    //% "Engine capacity (P.1)"
    QT_TRID_NOOP("lc-euvrc-eng-capacity");
    //% "Maximum net power (P.2)"
    QT_TRID_NOOP("lc-euvrc-eng-max-power");
    //% "Type of fuel (P.3)"
    QT_TRID_NOOP("lc-euvrc-eng-fuel-type");
    //% "Engine ID number (P.5)"
    QT_TRID_NOOP("lc-euvrc-eng-id-number");
    //% "Vehicle mass (G)"
    QT_TRID_NOOP("lc-euvrc-eng-vehicle-mass");
    //% "Max permissible laden mass (F.1)"
    QT_TRID_NOOP("lc-euvrc-eng-max-laden-mass");
    //% "Power/weight ratio (Q)"
    QT_TRID_NOOP("lc-euvrc-eng-power-weight");
    //% "Number of seats (S.1)"
    QT_TRID_NOOP("lc-euvrc-eng-seats");
    //% "Standing places (S.2)"
    QT_TRID_NOOP("lc-euvrc-eng-standing");
    //% "Number of axles (L)"
    QT_TRID_NOOP("lc-euvrc-eng-axles");
    //% "Wheelbase (M)"
    QT_TRID_NOOP("lc-euvrc-eng-wheelbase");
    //% "Max laden mass in service (F.2)"
    QT_TRID_NOOP("lc-euvrc-eng-max-laden-mass-service");
    //% "Max laden mass whole vehicle (F.3)"
    QT_TRID_NOOP("lc-euvrc-eng-max-laden-mass-whole");
    //% "Max braked trailer mass (O.1)"
    QT_TRID_NOOP("lc-euvrc-eng-braked-trailer");
    //% "Max unbraked trailer mass (O.2)"
    QT_TRID_NOOP("lc-euvrc-eng-unbraked-trailer");
    //% "Rated engine speed (P.4)"
    QT_TRID_NOOP("lc-euvrc-eng-rated-engine-speed");
    //% "Stationary sound level (U.1)"
    QT_TRID_NOOP("lc-euvrc-eng-stationary-sound");
    //% "Engine speed for sound ref (U.2)"
    QT_TRID_NOOP("lc-euvrc-eng-engine-speed-ref");
    //% "Drive-by sound level (U.3)"
    QT_TRID_NOOP("lc-euvrc-eng-drive-by-sound");
    //% "Fuel consumption (V.7)"
    QT_TRID_NOOP("lc-euvrc-eng-fuel-consumption");
    //% "CO2 emissions (V.7)"
    QT_TRID_NOOP("lc-euvrc-eng-co2");
    //% "Environmental category (V.9)"
    QT_TRID_NOOP("lc-euvrc-eng-env-category");
    //% "Fuel tank capacity (W)"
    QT_TRID_NOOP("lc-euvrc-eng-fuel-tank");

    // --- EU VRC holder field labels ---
    //% "Surname or business name (C.1.1)"
    QT_TRID_NOOP("lc-euvrc-holder-name");
    //% "Other names (C.1.2)"
    QT_TRID_NOOP("lc-euvrc-holder-other-names");
    //% "Address (C.1.3)"
    QT_TRID_NOOP("lc-euvrc-holder-address");

    // --- EU VRC user field labels ---
    //% "Surname or business name (C.3)"
    QT_TRID_NOOP("lc-euvrc-user-name");
    //% "Other names (C.3)"
    QT_TRID_NOOP("lc-euvrc-user-other-names");
    //% "Address (C.3)"
    QT_TRID_NOOP("lc-euvrc-user-address");

    // --- EU VRC national extension labels (Serbian) ---
    //% "Owner Personal Number"
    QT_TRID_NOOP("lc-euvrc-nat-owners-personal-no");
    //% "User Personal Number"
    QT_TRID_NOOP("lc-euvrc-nat-users-personal-no");
    //% "Vehicle Load"
    QT_TRID_NOOP("lc-euvrc-nat-vehicle-load");
    //% "Year of Production"
    QT_TRID_NOOP("lc-euvrc-nat-year-of-production");
    //% "Serial Number"
    QT_TRID_NOOP("lc-euvrc-nat-serial-number");

    // --- EU VRC print document labels ---
    //% "EU Vehicle Registration Certificate"
    QT_TRID_NOOP("lc-euvrc-doc-title");
    //% "Printing date"
    QT_TRID_NOOP("lc-euvrc-doc-printing-date");
    //% "Registration number (A)"
    QT_TRID_NOOP("lc-euvrc-doc-reg-number");
    //% "Date of first registration (B)"
    QT_TRID_NOOP("lc-euvrc-doc-first-reg-date");
    //% "Registration date (I)"
    QT_TRID_NOOP("lc-euvrc-doc-reg-date");
    //% "Expiry date (H)"
    QT_TRID_NOOP("lc-euvrc-doc-expiry-date");
    //% "Member state"
    QT_TRID_NOOP("lc-euvrc-doc-member-state");
    //% "Document number"
    QT_TRID_NOOP("lc-euvrc-doc-document-number");
    //% "Competent authority"
    QT_TRID_NOOP("lc-euvrc-doc-competent-authority");
    //% "Issuing authority"
    QT_TRID_NOOP("lc-euvrc-doc-issuing-authority");
    //% "Type approval number (K)"
    QT_TRID_NOOP("lc-euvrc-doc-type-approval-no");
    //% "Vehicle Data"
    QT_TRID_NOOP("lc-euvrc-doc-vehicle-data");
    //% "Make (D.1)"
    QT_TRID_NOOP("lc-euvrc-doc-make");
    //% "Type (D.2)"
    QT_TRID_NOOP("lc-euvrc-doc-type");
    //% "Commercial description (D.3)"
    QT_TRID_NOOP("lc-euvrc-doc-commercial-desc");
    //% "VIN (E)"
    QT_TRID_NOOP("lc-euvrc-doc-vin");
    //% "Category (J)"
    QT_TRID_NOOP("lc-euvrc-doc-category");
    //% "Colour (R)"
    QT_TRID_NOOP("lc-euvrc-doc-colour");
    //% "Maximum speed (T)"
    QT_TRID_NOOP("lc-euvrc-doc-max-speed");
    //% "Engine & Technical"
    QT_TRID_NOOP("lc-euvrc-doc-engine-technical");
    //% "Engine capacity (P.1)"
    QT_TRID_NOOP("lc-euvrc-doc-capacity");
    //% "Maximum net power (P.2)"
    QT_TRID_NOOP("lc-euvrc-doc-power");
    //% "Type of fuel (P.3)"
    QT_TRID_NOOP("lc-euvrc-doc-fuel-type");
    //% "Engine ID number (P.5)"
    QT_TRID_NOOP("lc-euvrc-doc-engine-number");
    //% "Vehicle mass (G)"
    QT_TRID_NOOP("lc-euvrc-doc-mass");
    //% "Max permissible laden mass (F.1)"
    QT_TRID_NOOP("lc-euvrc-doc-max-laden-mass");
    //% "Power/weight ratio (Q)"
    QT_TRID_NOOP("lc-euvrc-doc-power-weight");
    //% "Number of axles (L)"
    QT_TRID_NOOP("lc-euvrc-doc-axles");
    //% "Number of seats (S.1)"
    QT_TRID_NOOP("lc-euvrc-doc-seats");
    //% "Standing places (S.2)"
    QT_TRID_NOOP("lc-euvrc-doc-standing-places");
    //% "Wheelbase (M)"
    QT_TRID_NOOP("lc-euvrc-doc-wheelbase");
    //% "Holder Data"
    QT_TRID_NOOP("lc-euvrc-doc-holder-data");
    //% "Surname or business name (C.1.1)"
    QT_TRID_NOOP("lc-euvrc-doc-holder-name");
    //% "Other names (C.1.2)"
    QT_TRID_NOOP("lc-euvrc-doc-holder-other-names");
    //% "Address (C.1.3)"
    QT_TRID_NOOP("lc-euvrc-doc-holder-address");
    //% "User Data"
    QT_TRID_NOOP("lc-euvrc-doc-user-data");
    //% "Surname or business name (C.3)"
    QT_TRID_NOOP("lc-euvrc-doc-user-name");
    //% "Other names (C.3)"
    QT_TRID_NOOP("lc-euvrc-doc-user-other-names");
    //% "Address (C.3)"
    QT_TRID_NOOP("lc-euvrc-doc-user-address");
    //% "Ownership status (C.4)"
    QT_TRID_NOOP("lc-euvrc-doc-ownership-status");
    //% "Previous document"
    QT_TRID_NOOP("lc-euvrc-doc-previous-document");
    //% "Owner Data"
    QT_TRID_NOOP("lc-euvrc-doc-owner-data");
    //% "Surname or business name (C.2)"
    QT_TRID_NOOP("lc-euvrc-doc-owner-name");
    //% "National Extensions"
    QT_TRID_NOOP("lc-euvrc-doc-national-data");
    //% "Max laden mass in service (F.2)"
    QT_TRID_NOOP("lc-euvrc-doc-max-laden-mass-service");
    //% "Max laden mass whole vehicle (F.3)"
    QT_TRID_NOOP("lc-euvrc-doc-max-laden-mass-whole");
    //% "Max braked trailer mass (O.1)"
    QT_TRID_NOOP("lc-euvrc-doc-braked-trailer");
    //% "Max unbraked trailer mass (O.2)"
    QT_TRID_NOOP("lc-euvrc-doc-unbraked-trailer");
    //% "Rated engine speed (P.4)"
    QT_TRID_NOOP("lc-euvrc-doc-rated-engine-speed");
    //% "Stationary sound level (U.1)"
    QT_TRID_NOOP("lc-euvrc-doc-stationary-sound");
    //% "Engine speed for sound ref (U.2)"
    QT_TRID_NOOP("lc-euvrc-doc-engine-speed-ref");
    //% "Drive-by sound level (U.3)"
    QT_TRID_NOOP("lc-euvrc-doc-drive-by-sound");
    //% "Fuel consumption (V.7)"
    QT_TRID_NOOP("lc-euvrc-doc-fuel-consumption");
    //% "CO2 emissions (V.7)"
    QT_TRID_NOOP("lc-euvrc-doc-co2");
    //% "Environmental category (V.9)"
    QT_TRID_NOOP("lc-euvrc-doc-env-category");
    //% "Fuel tank capacity (W)"
    QT_TRID_NOOP("lc-euvrc-doc-fuel-tank");

    // eMRTD (Electronic Passport)
    // clang-format off
    //% "Authentication failed — travel document data could not be read. Check CAN or MRZ and reinsert the card to try again."
    // clang-format on
    QT_TRID_NOOP("lc-emrtd-no-data-message");
    //% "Personal Data"
    QT_TRID_NOOP("lc-personal-data-title");
    //% "Surname"
    QT_TRID_NOOP("lc-emrtd-surname");
    //% "Given Names"
    QT_TRID_NOOP("lc-emrtd-given-names");
    //% "Nationality"
    QT_TRID_NOOP("lc-emrtd-nationality");
    //% "Date of Birth"
    QT_TRID_NOOP("lc-emrtd-date-of-birth");
    //% "Document Data"
    QT_TRID_NOOP("lc-emrtd-document-data");
    //% "Document Number"
    QT_TRID_NOOP("lc-emrtd-doc-number");
    //% "Document Code"
    QT_TRID_NOOP("lc-emrtd-doc-code");
    //% "Issuing State"
    QT_TRID_NOOP("lc-emrtd-issuing-state");
    //% "Date of Expiry"
    QT_TRID_NOOP("lc-emrtd-date-of-expiry");
    //% "Personal Number"
    QT_TRID_NOOP("lc-emrtd-personal-number");
    //% "Additional Data"
    QT_TRID_NOOP("lc-emrtd-additional");
    //% "Issuing Information"
    QT_TRID_NOOP("lc-emrtd-issuing-info");

    //% "Travel Document"
    QT_TRID_NOOP("lc-emrtd-travel-document");
    //% "Signature / Mark"
    QT_TRID_NOOP("lc-emrtd-signature");
    //% "Issuing Authority"
    QT_TRID_NOOP("lc-emrtd-issuing-authority");
    //% "Date of Issue"
    QT_TRID_NOOP("lc-emrtd-date-of-issue");
    //% "Endorsements"
    QT_TRID_NOOP("lc-emrtd-endorsements");
    //% "Tax/Exit Requirements"
    QT_TRID_NOOP("lc-emrtd-tax-exit");
    //% "Full Name"
    QT_TRID_NOOP("lc-emrtd-full-name");
    //% "Other Names"
    QT_TRID_NOOP("lc-emrtd-other-names");
    //% "Place of Birth"
    QT_TRID_NOOP("lc-emrtd-place-of-birth");
    //% "Address"
    QT_TRID_NOOP("lc-emrtd-address");
    //% "Telephone"
    QT_TRID_NOOP("lc-emrtd-telephone");
    //% "Profession"
    QT_TRID_NOOP("lc-emrtd-profession");
    //% "Title"
    QT_TRID_NOOP("lc-emrtd-title");
    //% "Custody Information"
    QT_TRID_NOOP("lc-emrtd-custody-info");

    // eMRTD print-only translations
    //% "TRAVEL DOCUMENT: DATA PRINTING"
    QT_TRID_NOOP("lc-emrtd-doc-title");
    //% "Printing date"
    QT_TRID_NOOP("lc-emrtd-doc-printing-date");
    //% "Sex"
    QT_TRID_NOOP("lc-emrtd-doc-sex");

    // --- national annex (signed extra personal data) ---
    //% "Additional Personal Data"
    QT_TRID_NOOP("lc-annex-additional-data");
    //% "Address"
    QT_TRID_NOOP("lc-annex-address-label");
    //% "Street"
    QT_TRID_NOOP("lc-annex-street");
    //% "House Number"
    QT_TRID_NOOP("lc-annex-house-number");
    //% "House Letter"
    QT_TRID_NOOP("lc-annex-house-letter");
    //% "Entrance"
    QT_TRID_NOOP("lc-annex-entrance");
    //% "Floor"
    QT_TRID_NOOP("lc-annex-floor");
    //% "Apartment"
    QT_TRID_NOOP("lc-annex-apartment-number");
    //% "Place"
    QT_TRID_NOOP("lc-annex-place");
    //% "Community"
    QT_TRID_NOOP("lc-annex-community");
    //% "State"
    QT_TRID_NOOP("lc-annex-state");
    //% "Parent Given Name"
    QT_TRID_NOOP("lc-annex-parent-given-name");
    //% "Community of Birth"
    QT_TRID_NOOP("lc-annex-community-of-birth");
    //% "State of Birth"
    QT_TRID_NOOP("lc-annex-state-of-birth");
    //% "Document Number"
    QT_TRID_NOOP("lc-annex-document-serial");
    //% "Address Date"
    QT_TRID_NOOP("lc-annex-address-date");
    //% "Data Integrity"
    QT_TRID_NOOP("lc-annex-integrity");
    //% "Data Authenticity"
    QT_TRID_NOOP("lc-annex-authenticity");
    //% "Additional Data Verification"
    QT_TRID_NOOP("lc-annex-verification");
    //% "Travel Document Verification"
    QT_TRID_NOOP("lc-emrtd-security-status-travel-doc");

    // --- eMRTD security status ---
    //% "Data Integrity"
    QT_TRID_NOOP("lc-emrtd-security-integrity");
    //% "Data Authenticity"
    QT_TRID_NOOP("lc-emrtd-security-authenticity");
    //% "Chip Genuineness"
    QT_TRID_NOOP("lc-emrtd-security-genuineness");
    //% "Passed"
    QT_TRID_NOOP("lc-emrtd-security-passed");
    //% "Failed"
    QT_TRID_NOOP("lc-emrtd-security-failed");
    //% "Not Supported"
    QT_TRID_NOOP("lc-emrtd-security-not-supported");
    //% "Skipped"
    QT_TRID_NOOP("lc-emrtd-security-skipped");
    //% "Not Performed"
    QT_TRID_NOOP("lc-emrtd-security-not-performed");
    //% "Detailed Checks"
    QT_TRID_NOOP("lc-emrtd-security-details");
    // A read that stopped before the end. The reason texts finish the
    // sentence after "Read interrupted: ".
    //% "Read interrupted: %1"
    QT_TRID_NOOP("lc-emrtd-read-interrupted");
    //% "Read interrupted"
    QT_TRID_NOOP("lc-emrtd-read-interrupted-no-reason");
    //% "Data groups not read: %1"
    QT_TRID_NOOP("lc-emrtd-read-unread-groups");
    //% "National annex skipped"
    QT_TRID_NOOP("lc-emrtd-read-annex-skipped");
    //% "the secure channel to the document failed"
    QT_TRID_NOOP("lc-emrtd-read-channel-failed");
    //% "the document was removed from the reader"
    QT_TRID_NOOP("lc-emrtd-read-card-removed");
    //% "the reader was disconnected"
    QT_TRID_NOOP("lc-emrtd-read-reader-lost");

    // --- why the travel document's signer was or was not trusted ---
    //
    // Four of these five describe THIS installation's trust configuration and
    // arrive alongside NOT_PERFORMED: nothing was proven about the document,
    // so each names the fix rather than the document. Only the last arrives
    // alongside FAILED, and it is the only one allowed to sound like one.
    //
    // They name WHERE the fix is, and only now: until the Trust tab grew the
    // import, sending a reader to a control that did not exist would have been
    // worse than naming the action alone. The last one keeps its verdict
    // first — stale anchors are a real cause of a broken chain, but they are
    // the second reading, not the first.
    // lupdate //% markers must stay single-line; clang-format would wrap them.
    // clang-format off
    //% "No country signing certificates have been imported. Import a master list in Settings → Trust, then read the document again."
    QT_TRID_NOOP("lc-emrtd-csca-not-configured");
    //% "The country signing certificate store could not be read. Check that its path exists and is readable, or import a master list again in Settings → Trust, then read the document again."
    QT_TRID_NOOP("lc-emrtd-csca-anchors-unreadable");
    //% "The country signing certificate store holds no usable certificate. Import the master list again in Settings → Trust."
    QT_TRID_NOOP("lc-emrtd-csca-anchors-undecodable");
    //% "No country signing certificate is held for the country that issued this document. Import that country's master list in Settings → Trust."
    QT_TRID_NOOP("lc-emrtd-csca-no-anchor-for-issuer");
    //% "This document's signer does not lead to the country signing certificate held for its issuer. Do not rely on this document; have the issuing authority check it. If the certificates installed in Settings → Trust are out of date, import a current master list there."
    QT_TRID_NOOP("lc-emrtd-csca-chain-failed");
    // clang-format on

    // --- eMRTD new DG sections ---
    //% "Authentication"
    QT_TRID_NOOP("lc-emrtd-presence");
    //% "Data Groups"
    QT_TRID_NOOP("lc-emrtd-data-groups");
    //% "Authentication Method"
    QT_TRID_NOOP("lc-emrtd-auth-method");
    //% "BAC"
    QT_TRID_NOOP("lc-emrtd-auth-bac");
    //% "PACE (CAN)"
    QT_TRID_NOOP("lc-emrtd-auth-pace-can");
    //% "PACE (MRZ)"
    QT_TRID_NOOP("lc-emrtd-auth-pace-mrz");
    //% "Chip Authentication"
    QT_TRID_NOOP("lc-emrtd-auth-chip");
    //% "None (plain read)"
    QT_TRID_NOOP("lc-emrtd-auth-none");
    //% "Sex"
    QT_TRID_NOOP("lc-emrtd-sex");
    //% "Portrait"
    QT_TRID_NOOP("lc-emrtd-portrait");
    //% "Contacts"
    QT_TRID_NOOP("lc-emrtd-contacts");
    //% "Contact Name"
    QT_TRID_NOOP("lc-emrtd-contact-name");
    //% "Fingerprint Biometrics"
    QT_TRID_NOOP("lc-emrtd-biometric-fingerprint");
    //% "Iris Biometrics"
    QT_TRID_NOOP("lc-emrtd-biometric-iris");
    //% "Access restricted (EAC required)"
    QT_TRID_NOOP("lc-emrtd-biometric-eac-required");
    //% "National Data"
    QT_TRID_NOOP("lc-emrtd-national-data");
    //% "Tag"
    QT_TRID_NOOP("lc-emrtd-national-tag");
    //% "Value"
    QT_TRID_NOOP("lc-emrtd-national-value");

    // --- Signing UI ---
    //% "Sign"
    QT_TRID_NOOP("lc-sign-button");
    //% "Sign with this certificate"
    QT_TRID_NOOP("lc-sign-with-cert");
    //% "Sign Documents — %1"
    QT_TRID_NOOP("lc-sign-wizard-title");
    //% "Select files"
    QT_TRID_NOOP("lc-sign-select-files");
    //% "Formats: %1"
    QT_TRID_NOOP("lc-sign-formats-desc");
    //% "B-B (Basic)"
    QT_TRID_NOOP("lc-sign-level-bb");
    //% "B-T (with Timestamp)"
    QT_TRID_NOOP("lc-sign-level-bt");
    //% "B-LT (Long Term)"
    QT_TRID_NOOP("lc-sign-level-blt");
    //% "B-LTA (Long Term with Archive)"
    QT_TRID_NOOP("lc-sign-level-blta");
    //% "Output folder:"
    QT_TRID_NOOP("lc-sign-output-folder");
    //% "Change..."
    QT_TRID_NOOP("lc-sign-change-folder");
    //% "of %1"
    QT_TRID_NOOP("lc-sign-page-of-total");
    //% "Add visual signature"
    QT_TRID_NOOP("lc-sign-visual-sig");
    //% "Sign"
    QT_TRID_NOOP("lc-sign-btn-sign");
    //% "Back"
    QT_TRID_NOOP("lc-sign-btn-back");
    //% "Next"
    QT_TRID_NOOP("lc-sign-btn-next");
    //% "Certificate"
    QT_TRID_NOOP("lc-sign-summary-cert");
    //% "Files"
    QT_TRID_NOOP("lc-sign-summary-files");
    //% "Signing complete: %1 succeeded, %2 failed"
    QT_TRID_NOOP("lc-sign-complete");
    //% "You will confirm and enter your PIN in the system dialog %n times."
    QT_TRID_N_NOOP("lc-sign-consent-hint");
    //% "OK: %1 → %2"
    QT_TRID_NOOP("lc-sign-ok");
    //% "Previous"
    QT_TRID_NOOP("lc-sign-page-prev");
    //% "Next"
    QT_TRID_NOOP("lc-sign-page-next");
    //% "Reason:"
    QT_TRID_NOOP("lc-sign-visual-reason");
    //% "e.g. Contract approval"
    QT_TRID_NOOP("lc-sign-visual-reason-placeholder");
    //% "Location:"
    QT_TRID_NOOP("lc-sign-visual-location");
    //% "e.g. Belgrade, Serbia"
    QT_TRID_NOOP("lc-sign-visual-location-placeholder");
    //% "Select output folder"
    QT_TRID_NOOP("lc-sign-select-output-folder");
    //% "Signature level:"
    QT_TRID_NOOP("lc-sign-level-label");
    //% "TSA server:"
    QT_TRID_NOOP("lc-sign-tsa-label");
    //% "For a qualified signature, use a qualified TSA from your certificate authority"
    QT_TRID_NOOP("lc-sign-tsa-info");
    //% "Add TSA server"
    QT_TRID_NOOP("lc-sign-tsa-add-title");
    //% "Enter TSA server URL:"
    QT_TRID_NOOP("lc-sign-tsa-add-prompt");
    //% "+ Add TSA server..."
    QT_TRID_NOOP("lc-sign-tsa-add-item");
    //% "Cancel"
    QT_TRID_NOOP("lc-sign-btn-cancel");
    //% "Done"
    QT_TRID_NOOP("lc-sign-btn-done");
    //% "Copy"
    QT_TRID_NOOP("lc-sign-copy-error");
    //% "Max file size: 256 MB. ZIP archives for ASiC-E: up to 100,000 files, 256 MB decompressed."
    QT_TRID_NOOP("lc-sign-limits-info");
    //% "One signing run takes at most %1 files. The files beyond that were not added."
    QT_TRID_NOOP("lc-sign-too-many-files");
    //% "Each file is confirmed separately — %n confirmations."
    QT_TRID_N_NOOP("lc-sign-sequential-notice");
    //% "Select a file and press Delete to remove it"
    QT_TRID_NOOP("lc-sign-filelist-tooltip");

    // Visual signature text labels (embedded in signed PDF)
    //% "Digitally signed by:"
    QT_TRID_NOOP("lc-sign-visual-text-signed-by");
    //% "Issued by:"
    QT_TRID_NOOP("lc-sign-visual-text-issued-by");
    //% "Date:"
    QT_TRID_NOOP("lc-sign-visual-text-date");
    //% "Reason:"
    QT_TRID_NOOP("lc-sign-visual-text-reason");
    //% "Location:"
    QT_TRID_NOOP("lc-sign-visual-text-location");

    // Wizard header
    //% "Sign Documents"
    QT_TRID_NOOP("lc-sign-wizard-header-title");
    //% "Files"
    QT_TRID_NOOP("lc-sign-step-files");
    //% "Place"
    QT_TRID_NOOP("lc-sign-step-place");
    //% "Sign"
    QT_TRID_NOOP("lc-sign-step-sign");

    // Drop zone
    //% "Drop PDF or other files here"
    QT_TRID_NOOP("lc-sign-drop-primary");
    //% "or"
    QT_TRID_NOOP("lc-sign-drop-or");
    //% "browse files"
    QT_TRID_NOOP("lc-sign-drop-browse");

    // Sign page summary
    //% "Level"
    QT_TRID_NOOP("lc-sign-summary-level");

    // Expired certificate warning
    //% "Expired Certificate"
    QT_TRID_NOOP("lc-sign-expired-cert-title");
    //% "The selected certificate has expired. At B-B level, the signature will not include revocation "
    //% "data. Continue anyway?"
    QT_TRID_NOOP("lc-sign-expired-cert-message");
    //% "Output Folder Error"
    QT_TRID_NOOP("lc-sign-output-folder-error-title");
    //% "Could not create the output folder."
    QT_TRID_NOOP("lc-sign-output-folder-error-message");
    //% "Invalid TSA URL"
    QT_TRID_NOOP("lc-sign-tsa-invalid-title");
    //% "The configured Timestamp Authority URL is not a valid https:// endpoint."
    QT_TRID_NOOP("lc-sign-tsa-invalid-message");

    // --- menu bar ---
    //% "Edit"
    QT_TRID_NOOP("lc-menu-edit");
    //% "Settings..."
    QT_TRID_NOOP("lc-menu-settings");
    //% "Help"
    QT_TRID_NOOP("lc-menu-help");
    //% "About LibreCelik"
    QT_TRID_NOOP("lc-menu-about");
    //% "About Qt"
    QT_TRID_NOOP("lc-menu-about-qt");
    //% "Services"
    QT_TRID_NOOP("lc-menu-services");
    //% "Hide LibreCelik"
    QT_TRID_NOOP("lc-menu-hide");
    //% "Hide Others"
    QT_TRID_NOOP("lc-menu-hide-others");
    //% "Show All"
    QT_TRID_NOOP("lc-menu-show-all");
    //% "Quit LibreCelik"
    QT_TRID_NOOP("lc-menu-quit");
    //% "About LibreCelik"
    QT_TRID_NOOP("lc-about-title");

    // --- settings dialog ---
    //% "Settings"
    QT_TRID_NOOP("lc-settings-title");
    //% "General"
    QT_TRID_NOOP("lc-settings-tab-general");
    //% "Signing"
    QT_TRID_NOOP("lc-settings-tab-signing");
    //% "Trust"
    QT_TRID_NOOP("lc-settings-tab-trust");
    //% "Language:"
    QT_TRID_NOOP("lc-settings-language");
    //% "Default signature level:"
    QT_TRID_NOOP("lc-settings-default-level");
    //% "Default output folder:"
    QT_TRID_NOOP("lc-settings-default-output");
    //% "Same as input file"
    QT_TRID_NOOP("lc-settings-output-placeholder");
    //% "TSA servers:"
    QT_TRID_NOOP("lc-settings-tsa-servers");
    //% "Trusted Lists"
    QT_TRID_NOOP("lc-settings-tl-servers");
    //% "+ Add Trusted List..."
    QT_TRID_NOOP("lc-settings-tl-add-item");
    //% "Add Trusted List"
    QT_TRID_NOOP("lc-settings-tl-add-title");
    //% "Type:"
    QT_TRID_NOOP("lc-settings-tl-type");
    //% "Loading:"
    QT_TRID_NOOP("lc-settings-tl-loading");

    // --- country-signing (CSCA) anchors, installed from an ICAO master list ---
    //
    // Import only, deliberately: a "sources" list nothing fetches from would
    // leave a reader believing they had configured something.
    // lupdate //% markers must stay single-line; clang-format would wrap them.
    // clang-format off
    //% "Country Signing Anchors"
    QT_TRID_NOOP("lc-settings-csca-anchors");
    //% "Import Master List…"
    QT_TRID_NOOP("lc-settings-csca-import");
    //% "Select an ICAO Master List"
    QT_TRID_NOOP("lc-settings-csca-import-title");
    //% "Master lists (*.ml *.mls *.ldif);;All files (*)"
    QT_TRID_NOOP("lc-settings-csca-import-filter");
    //% "Nothing is installed: there are no country signing anchors. Import a master list to install them."
    QT_TRID_NOOP("lc-settings-csca-state-none");
    //% "Installed anchors: %1. Issuing countries: %2."
    QT_TRID_NOOP("lc-settings-csca-state-anchors");
    //% "These anchors come from more than one publisher, so no single publisher or signing date is shown."
    QT_TRID_NOOP("lc-settings-csca-state-publishers");
    //% "The publisher's identity was established."
    QT_TRID_NOOP("lc-settings-csca-state-pinned");
    //% "The publisher's identity was seen but not established: the list vouches only for itself. Recognise it by the fingerprint, do not take it as verified."
    QT_TRID_NOOP("lc-settings-csca-state-unpinned");
    //% "The identity of every publisher was established."
    QT_TRID_NOOP("lc-settings-csca-state-pinned-all");
    //% "The identity of at least one publisher was not established: these lists vouch only for themselves, do not take them as verified."
    QT_TRID_NOOP("lc-settings-csca-state-unpinned-some");
    //% "Publisher fingerprint (SHA-256): %1"
    QT_TRID_NOOP("lc-settings-csca-state-fingerprint");
    //% "List accepted: %1"
    QT_TRID_NOOP("lc-settings-csca-state-accepted");
    //% "List signed: %1"
    QT_TRID_NOOP("lc-settings-csca-state-signed");
    //% "A later list that is not newer than this one will be refused."
    QT_TRID_NOOP("lc-settings-csca-rollback-on");
    //% "This list carries no signing time, so a later list cannot be checked for rolling the anchors back."
    QT_TRID_NOOP("lc-settings-csca-rollback-off");
    // Says what to do next, because nothing else does: anchors are consulted
    // when a document is read, so a list imported while a passport sits on the
    // reader changes nothing until it is read again. The owner hit exactly
    // this -- the import succeeded and the screen gave no hint that the next
    // step was his.
    //% "The master list was installed. Read the document again for the new anchors to take effect."
    QT_TRID_NOOP("lc-settings-csca-installed");
    //% "Nothing was installed: this list is not newer than the one already in place. The same list is already installed, and an older one would roll the anchors back."
    QT_TRID_NOOP("lc-settings-csca-replayed");
    //% "Nothing was installed: this file is not a signed ICAO master list, or the signature over it did not verify. Check that you chose the master list itself and not another file from the download."
    QT_TRID_NOOP("lc-settings-csca-refused");
    //% "That file could not be opened. Check that it exists and is readable."
    QT_TRID_NOOP("lc-settings-csca-unreadable");
    // Where a master list comes from. Named because the import is unusable
    // without one and the term alone tells a first-time reader nothing; the %1
    // is the address, filled in at render time so the three catalogues cannot
    // drift apart on it.
    //% "A master list is a signed collection of the country signing certificates that passports are checked against."
    QT_TRID_NOOP("lc-settings-csca-what");
    //% "Download it from the ICAO Public Key Directory at %1 — take the master list download, the file named icaopkd-002-complete-NNN.ldif. It carries every publishing country's master list, and they are installed in one import. The download is public: no PKD membership is needed."
    QT_TRID_NOOP("lc-settings-csca-where");
    //% "Downloading it means accepting ICAO's terms and conditions, so LibreCelik never fetches a master list by itself. Download the file, then import it here."
    QT_TRID_NOOP("lc-settings-csca-manual");
    // clang-format on
    //% "Last used TSA server:"
    QT_TRID_NOOP("lc-settings-last-tsa");
    //% "The agent refused this change."
    QT_TRID_NOOP("lc-settings-config-refused");
    //% "You are not authorized to change this setting."
    QT_TRID_NOOP("lc-settings-config-unauthorized");
    //% "The authorization service did not answer. Nothing was changed; try again."
    QT_TRID_NOOP("lc-settings-config-undecided");
    //% "Signing and trust preferences are kept by the agent. Start it to change them."
    QT_TRID_NOOP("lc-settings-needs-agent");
    //% "Settings from version 4.2 are no longer imported. The agent keeps them now; set them again here."
    QT_TRID_NOOP("lc-settings-legacy-import-dropped");
    //% "Invalid URL"
    QT_TRID_NOOP("lc-settings-invalid-url-title");
    //% "Please enter a valid https address."
    QT_TRID_NOOP("lc-settings-invalid-url-msg");

    // Standard QDialogButtonBox button labels — registered to override KDE
    // Plasma's kwidgetsaddons6_qt.qm translator that auto-loads on the Qt
    // platform integration and translates these to Cyrillic Serbian
    // regardless of the app's selected locale. Applied via
    // librecelik::ButtonBox::retranslateUi (src/utils/buttonbox.h) for
    // explicit QDialogButtonBox uses, and librecelik::dialogs::*
    // (src/utils/dialogs.h) for QMessageBox / QInputDialog convenience
    // calls.
    //% "OK"
    QT_TRID_NOOP("lc-btn-ok");
    //% "Cancel"
    QT_TRID_NOOP("lc-btn-cancel");
    //% "Close"
    QT_TRID_NOOP("lc-btn-close");
    //% "Apply"
    QT_TRID_NOOP("lc-btn-apply");
    //% "Save"
    QT_TRID_NOOP("lc-btn-save");
    //% "Reset"
    QT_TRID_NOOP("lc-btn-reset");
    //% "Restore Defaults"
    QT_TRID_NOOP("lc-btn-restore-defaults");
    //% "Yes"
    QT_TRID_NOOP("lc-btn-yes");
    //% "No"
    QT_TRID_NOOP("lc-btn-no");
    //% "Help"
    QT_TRID_NOOP("lc-btn-help");
    //% "Abort"
    QT_TRID_NOOP("lc-btn-abort");
    //% "Retry"
    QT_TRID_NOOP("lc-btn-retry");
    //% "Ignore"
    QT_TRID_NOOP("lc-btn-ignore");
    //% "Discard"
    QT_TRID_NOOP("lc-btn-discard");

    // --- signing wizard PKCS#11 slot labels (multi-PIN cards) ---
    // Used by librecelik::signing::formatSlotLabel to render one
    // dropdown entry per PKCS#11 slot for cards exposing multiple
    // PINs (e.g. some eID cards' Auth + Signing (QSCD) slots).
    //% "Authentication"
    QT_TRID_NOOP("lc-pin-label-auth");
    //% "Signing (QSCD)"
    QT_TRID_NOOP("lc-pin-label-qscd");
    //% "Signing"
    QT_TRID_NOOP("lc-pin-label-sign");

    // --- agent layer ---
    // Rendered by librecelik::agent::errorText / phaseText / outcomeText
    // (src/agent/errortext.cpp), which map the agent's wire-frozen error
    // taxonomy, the client library's transport-level call-failure
    // classification, the operation progress phases and the credential
    // mutation outcomes onto these ids. All four vocabularies are
    // append-only upstream, so each mapping keeps a catch-all arm and the
    // generic/created/unspecified ids below are what an enumerator newer
    // than this build renders as.

    // Agent error taxonomy (wire-frozen ErrorCode).
    //% "The card was removed before the operation finished."
    QT_TRID_NOOP("lc-agent-error-card-removed");
    //% "The PIN or access code entered was incorrect."
    QT_TRID_NOOP("lc-agent-error-credential-wrong");
    //% "The card credential is blocked. Unblock it before trying again."
    QT_TRID_NOOP("lc-agent-error-credential-blocked");
    //% "Communication with the card reader failed."
    QT_TRID_NOOP("lc-agent-error-communication");
    //% "The data read from the card could not be interpreted."
    QT_TRID_NOOP("lc-agent-error-parse");
    //% "This card is not supported."
    QT_TRID_NOOP("lc-agent-error-unsupported-card");
    //% "Authentication with the card failed."
    QT_TRID_NOOP("lc-agent-error-auth-failed");
    //% "The secure entry prompt could not be shown."
    QT_TRID_NOOP("lc-agent-error-prompter");
    //% "This card does not support the requested operation."
    QT_TRID_NOOP("lc-agent-error-capability-missing");
    //% "The operation timed out."
    QT_TRID_NOOP("lc-agent-error-watchdog");
    //% "The selected certificate could not be found on the card."
    QT_TRID_NOOP("lc-agent-error-key-not-found");
    //% "More than one key matched the selection."
    QT_TRID_NOOP("lc-agent-error-key-ambiguous");
    //% "The signing certificate has expired."
    QT_TRID_NOOP("lc-agent-error-cert-expired-blocked");
    //% "The document was not signed: the issuer of the signing certificate was not found in the Trusted Lists that "
    //% "could be loaded. Check the internet connection and the Trusted Lists in the settings, then try again, or "
    //% "choose level B-T."
    QT_TRID_NOOP("lc-agent-error-chain-incomplete");
    //% "The timestamp authority is unreachable."
    QT_TRID_NOOP("lc-agent-error-tsa-unreachable");
    //% "The signing engine reported an error."
    QT_TRID_NOOP("lc-agent-error-signing-engine");
    //% "Too many signing requests. Try again shortly."
    QT_TRID_NOOP("lc-agent-error-rate-limited");
    //% "The signing service is not set up correctly — its security module could not be loaded. "
    //% "Check the installation."
    QT_TRID_NOOP("lc-agent-error-engine-unavailable");
    //% "The document you tried to sign is invalid or could not be read. Check the file."
    QT_TRID_NOOP("lc-agent-error-invalid-document");
    //% "The entry window closed before a code was entered. Try again."
    QT_TRID_NOOP("lc-agent-error-entry-expired");
    //% "The key cannot be used until a step that this software does not offer for it has been completed."
    QT_TRID_NOOP("lc-agent-error-key-not-active");
    // This and the next also cover a status nobody could obtain: a translation
    // must not claim a revocation.
    //% "The document was not signed: the signing certificate could not be confirmed as valid. "
    //% "It may be revoked, or its status is not available right now. "
    //% "Check the internet connection and try again; if it keeps happening, contact the certificate's issuer."
    QT_TRID_NOOP("lc-agent-error-revocation-unavailable");
    //% "The document was not signed: the certificate of the timestamp server (TSA) could not be confirmed as valid. "
    //% "Choose level B-T or another TSA server."
    QT_TRID_NOOP("lc-agent-error-tsa-revocation-unavailable");
    //% "The credential window helper is out of date. Restart your session."
    QT_TRID_NOOP("lc-agent-error-helper-too-old");
    //% "The document was signed, but the signed file could not be written to the output folder."
    QT_TRID_NOOP("lc-agent-error-artifact-write");
    //% "The operation did not finish, and no reason was reported."
    QT_TRID_NOOP("lc-agent-error-generic");

    // Agent-authored message keys this build names for itself.
    //
    // A key earns an entry here ONLY when the line below is at least as
    // informative as what the agent sent alongside it. Most of the agent's
    // vocabulary travels with an error code the taxonomy above already phrases
    // more precisely, and a coarser key would displace that; the rest travel
    // with prose that carries a specific reason no fixed string can restate.
    // Which keys get a sentence is the client library's list
    // (FailureCopy.h, kLocalizedMessageKeys); errortext.cpp holds the copy.
    //% "The operation was cancelled."
    QT_TRID_NOOP("lc-agent-msg-cancelled");

    // Transport-level call failures (client-local CallError).
    //% "Could not reach the smart card service. Check that it is installed and running."
    QT_TRID_NOOP("lc-agent-call-unavailable");
    //% "The smart card service did not answer in time. Try again."
    QT_TRID_NOOP("lc-agent-call-timeout");
    //% "Permission to use the smart card service was denied."
    QT_TRID_NOOP("lc-agent-call-access-denied");
    //% "This request was refused before any work on it started."
    QT_TRID_NOOP("lc-agent-call-invalid-arguments");
    //% "The connection to the smart card service was lost. Try again."
    QT_TRID_NOOP("lc-agent-call-transport");
    //% "The smart card service replied in a way this application does not understand. "
    //% "The two may be different versions."
    QT_TRID_NOOP("lc-agent-call-protocol");

    // Operation progress phases.
    //% "Preparing..."
    QT_TRID_NOOP("lc-agent-phase-created");
    //% "Connecting to the card..."
    QT_TRID_NOOP("lc-agent-phase-connecting");
    //% "Waiting for your confirmation..."
    QT_TRID_NOOP("lc-agent-phase-awaiting-consent");
    //% "Authenticating..."
    QT_TRID_NOOP("lc-agent-phase-authenticating");
    //% "Reading the card..."
    QT_TRID_NOOP("lc-agent-phase-reading");
    //% "Signing..."
    QT_TRID_NOOP("lc-agent-phase-signing");
    //% "Contacting the timestamp authority..."
    QT_TRID_NOOP("lc-agent-phase-timestamping");
    //% "Finished"
    QT_TRID_NOOP("lc-agent-phase-done");
    //% "Waiting for another operation on this card..."
    QT_TRID_NOOP("lc-agent-phase-queued");

    // Credential mutation outcomes.
    //% "No result was reported."
    QT_TRID_NOOP("lc-agent-outcome-unspecified");
    //% "Done."
    QT_TRID_NOOP("lc-agent-outcome-ok");
    //% "Cancelled."
    QT_TRID_NOOP("lc-agent-outcome-cancelled");
    //% "A required field was missing from the request."
    QT_TRID_NOOP("lc-agent-outcome-missing-fields");
    //% "The PIN entered was incorrect."
    QT_TRID_NOOP("lc-agent-outcome-invalid-pin");
    //% "The credential is blocked."
    QT_TRID_NOOP("lc-agent-outcome-blocked");
    //% "The card reported an internal error."
    QT_TRID_NOOP("lc-agent-outcome-plugin-error");
    //% "This card does not support that operation."
    QT_TRID_NOOP("lc-agent-outcome-unsupported");
    //% "The signing key could not be activated."
    QT_TRID_NOOP("lc-agent-outcome-key-activation-failed");
    //% "The card was removed before the change was made."
    QT_TRID_NOOP("lc-agent-outcome-card-removed");
    //% "The entry window closed before a code was entered. Try again."
    QT_TRID_NOOP("lc-agent-outcome-entry-expired");
}

QT_WARNING_POP
