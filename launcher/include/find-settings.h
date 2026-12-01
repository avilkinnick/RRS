#ifndef     FIND_SETTINGS_H
#define     FIND_SETTINGS_H

#include    <CfgEditor.h>

#include    <QString>
#include    <QVariant>

const QVariant *findSetting(const QString &setting,
                            const FieldsDataList &fd_list);

bool changeSetting(const QString &setting,
                   FieldsDataList &fd_list,
                   QVariant value);

#endif // FIND_SETTINGS_H
