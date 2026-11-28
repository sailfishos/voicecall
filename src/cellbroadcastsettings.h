/*
 * This file is a part of the Voice Call Manager project
 *
 * Copyright (C) 2026 Jolla Mobile Ltd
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
#ifndef CELLBROADCASTSETTINGS_H
#define CELLBROADCASTSETTINGS_H

/*
 * CellBroadcastSettingItem is MDConfItem with mlite, else a QSettings
 * stand-in with the same API.
 */

#ifdef HAVE_MLITE

#include <MDConfItem>

typedef MDConfItem CellBroadcastSettingItem;

#else

#include <QObject>
#include <QString>
#include <QVariant>

/*
 * The parts of MDConfItem cell broadcast uses, with dconf key names.
 * Per-process: only voicecall-manager writes these keys.
 */
class CellBroadcastSettingItem : public QObject
{
    Q_OBJECT

public:
    explicit CellBroadcastSettingItem(const QString &key, QObject *parent = 0);
    ~CellBroadcastSettingItem();

    QString key() const;
    QVariant value() const;
    QVariant value(const QVariant &def) const;
    void set(const QVariant &val);
    void unset();

Q_SIGNALS:
    void valueChanged();

private:
    const QString m_key;
};

#endif // HAVE_MLITE

#endif // CELLBROADCASTSETTINGS_H
