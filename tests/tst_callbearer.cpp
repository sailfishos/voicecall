// Copyright (C) 2026 Jolla Mobile Ltd
// SPDX-License-Identifier: GPL-2.0-or-later

#include "ofonovoicecallhandler.h"
#include "ofonovoicecallprovider.h"
#include "voicecallhandlerdbusadapter.h"

#include <qofonovoicecall.h>
#include <QSignalSpy>
#include <QTest>

class TestCallBearer : public QObject
{
    Q_OBJECT

private slots:
    void ofonoBearer()
    {
        OfonoVoiceCallProvider provider(QString(), nullptr);
        OfonoVoiceCallHandler handler(QStringLiteral("1"), QString(), &provider, nullptr);
        VoiceCallHandlerDBusAdapter adapter(&handler);
        QSignalSpy changes(&adapter, &VoiceCallHandlerDBusAdapter::bearerChanged);
        QOfonoVoiceCall *call = handler.findChild<QOfonoVoiceCall *>();
        QVERIFY(call);
        QCOMPARE(adapter.bearer(), QStringLiteral("unknown"));

        QVariantMap properties;
        properties.insert(QStringLiteral("Bearer"), QStringLiteral("iwlan"));
        call->setObjectPath(QStringLiteral("/test/voicecall01"), &properties);
        QCOMPARE(adapter.getProperties().value(QStringLiteral("bearer")).toString(),
                 QStringLiteral("iwlan"));
        QCOMPARE(changes.count(), 1);
        QCOMPARE(changes.takeFirst().first().toString(), QStringLiteral("iwlan"));

        call->setVoiceCallPath(QString());
        QCOMPARE(adapter.bearer(), QStringLiteral("unknown"));
        QCOMPARE(changes.count(), 1);
        QCOMPARE(changes.takeFirst().first().toString(), QStringLiteral("unknown"));
    }
};

QTEST_GUILESS_MAIN(TestCallBearer)
#include "tst_callbearer.moc"
