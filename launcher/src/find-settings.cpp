#include    <find-settings.h>

#include    <CfgEditor.h>

#include    <QString>
#include    <QVariant>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
const QVariant *findSetting(const QString &setting,
                            const FieldsDataList &fd_list)
{
    for (const auto &[key, value] : fd_list)
    {
        if (key == setting)
        {
            return &value;
        }
    }

    return nullptr;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
bool changeSetting(const QString &setting,
                   FieldsDataList &fd_list,
                   QVariant value)
{
    for (auto &[key, v] : fd_list)
    {
        if (key == setting)
        {
            v = value;
            return true;
        }
    }

    return false;
}
