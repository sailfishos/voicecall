/*
 * This file is a part of the Voice Call Manager project
 *
 * Copyright (C) 2011-2012  Tom Swindell <t.swindell@rubyx.co.uk>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 */
#include "common.h"
#include "ngfringtoneplugin.h"

#include <voicecallmanagerinterface.h>

#include <NgfClient>

#include <QtPlugin>

class NgfRingtonePluginPrivate
{
    Q_DECLARE_PUBLIC(NgfRingtonePlugin)

public:
    NgfRingtonePluginPrivate(NgfRingtonePlugin *q)
        : q_ptr(q), manager(nullptr), currentCall(nullptr), activeCallCount(0), ngf(nullptr), ringtoneEventId(0)
    {}

    NgfRingtonePlugin *q_ptr;
    VoiceCallManagerInterface *manager;

    AbstractVoiceCallHandler *currentCall;
    int activeCallCount;

    Ngf::Client *ngf;
    quint32 ringtoneEventId;
};

NgfRingtonePlugin::NgfRingtonePlugin(QObject *parent)
    : AbstractVoiceCallManagerPlugin(parent)
    , d_ptr(new NgfRingtonePluginPrivate(this))
{
    TRACE
}

NgfRingtonePlugin::~NgfRingtonePlugin()
{
    TRACE
    delete this->d_ptr;
}

QString NgfRingtonePlugin::pluginId() const
{
    TRACE
    return PLUGIN_NAME;
}

bool NgfRingtonePlugin::initialize()
{
    TRACE
    Q_D(NgfRingtonePlugin);
    d->ngf = new Ngf::Client(this);
    return true;
}

bool NgfRingtonePlugin::configure(VoiceCallManagerInterface *manager)
{
    TRACE
    Q_D(NgfRingtonePlugin);
    d->manager = manager;

    QObject::connect(d->ngf, SIGNAL(connectionStatus(bool)), SLOT(onConnectionStatus(bool)));
    QObject::connect(d->ngf, SIGNAL(eventFailed(quint32)), SLOT(onEventFailed(quint32)));
    QObject::connect(d->ngf, SIGNAL(eventCompleted(quint32)), SLOT(onEventCompleted(quint32)));
    QObject::connect(d->ngf, SIGNAL(eventPlaying(quint32)), SLOT(onEventPlaying(quint32)));
    QObject::connect(d->ngf, SIGNAL(eventPaused(quint32)), SLOT(onEventPaused(quint32)));

    return true;
}

bool NgfRingtonePlugin::start()
{
    TRACE
    Q_D(NgfRingtonePlugin);

    QObject::connect(d->manager, SIGNAL(voiceCallAdded(AbstractVoiceCallHandler*)), SLOT(onVoiceCallAdded(AbstractVoiceCallHandler*)));
    QObject::connect(d->manager, SIGNAL(playRingtoneRequested(QString)), SLOT(onPlayRingtoneRequested(QString)));
    QObject::connect(d->manager, SIGNAL(silenceRingtoneRequested()), SLOT(onSilenceRingtoneRequested()));

    d->ngf->connect();
    return true;
}

bool NgfRingtonePlugin::suspend()
{
    TRACE
    return true;
}

bool NgfRingtonePlugin::resume()
{
    TRACE
    return true;
}

void NgfRingtonePlugin::finalize()
{
    TRACE
}

void NgfRingtonePlugin::onVoiceCallAdded(AbstractVoiceCallHandler *handler)
{
    TRACE
    Q_D(NgfRingtonePlugin);

    ++d->activeCallCount;
    DEBUG_T("Active call count: %d", d->activeCallCount);

    QObject::connect(handler, SIGNAL(statusChanged(VoiceCallStatus)), SLOT(onVoiceCallStatusChanged()));
    QObject::connect(handler, SIGNAL(destroyed()), SLOT(onVoiceCallDestroyed()));
    if (handler->status() != AbstractVoiceCallHandler::STATUS_NULL)
        onVoiceCallStatusChanged(handler);
}

void NgfRingtonePlugin::onVoiceCallStatusChanged(AbstractVoiceCallHandler *handler)
{
    TRACE
    Q_D(NgfRingtonePlugin);

    if (!handler) {
        handler = qobject_cast<AbstractVoiceCallHandler*>(sender());
        if (!handler)
            return;
    }

    DEBUG_T("Voice call status changed to: %s", qPrintable(handler->statusText()));

    if (handler->status() != AbstractVoiceCallHandler::STATUS_INCOMING) {
        if (d->currentCall == handler) {
            d->currentCall = nullptr;

            if (d->ringtoneEventId) {
                DEBUG_T("Stopping ringtone");
                d->ngf->stop("ringtone");
                d->ringtoneEventId = 0;
            }
        }
    } else if (!d->currentCall) {
        d->currentCall = handler;
    }
}

void NgfRingtonePlugin::onVoiceCallDestroyed()
{
    TRACE
    Q_D(NgfRingtonePlugin);

    if (d->currentCall == sender()) {
        d->currentCall = nullptr;

        if (d->ringtoneEventId) {
            DEBUG_T("Stopping ringtone");
            d->ngf->stop("ringtone");
            d->ringtoneEventId = 0;
        }
    }

    --d->activeCallCount;
    DEBUG_T("Active call count: %d", d->activeCallCount);
}

void NgfRingtonePlugin::onPlayRingtoneRequested(const QString &ringtonePath)
{
    TRACE
    Q_D(NgfRingtonePlugin);

    if (d->ringtoneEventId != 0 || !d->currentCall) {
        return;
    }

    QMap<QString, QVariant> props;
    if (d->activeCallCount > 1) {
        props.insert("play.mode", "short");
    }

    if (d->currentCall->provider()->providerType() != "tel") {
        props.insert("type", "voip");
    }

    if (!ringtonePath.isEmpty()) {
        props.insert("sound.filename", ringtonePath);
    }

    d->ringtoneEventId = d->ngf->play("ringtone", props);
    DEBUG_T("Playing ringtone, event id: %u", d->ringtoneEventId);
}

void NgfRingtonePlugin::onSilenceRingtoneRequested()
{
    TRACE
    Q_D(NgfRingtonePlugin);
    if (d->ringtoneEventId) {
        DEBUG_T("Pausing ringtone due to silence");
        d->ngf->pause("ringtone");
    }
}

void NgfRingtonePlugin::onConnectionStatus(bool connected)
{
    Q_UNUSED(connected)
    TRACE
    DEBUG_T("Connection to NGF daemon changed to: %s", connected ? "connected" : "disconnected");
}

void NgfRingtonePlugin::onEventFailed(quint32 eventId)
{
    Q_UNUSED(eventId)
    TRACE
}

void NgfRingtonePlugin::onEventCompleted(quint32 eventId)
{
    Q_UNUSED(eventId)
    TRACE
}

void NgfRingtonePlugin::onEventPlaying(quint32 eventId)
{
    Q_UNUSED(eventId)
    TRACE
}

void NgfRingtonePlugin::onEventPaused(quint32 eventId)
{
    Q_UNUSED(eventId)
    TRACE
}
