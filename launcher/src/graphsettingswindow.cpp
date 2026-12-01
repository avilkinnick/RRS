#include    "graphsettingswindow.h"
#include    "ui_graphsettingswindow.h"

#include    <filesystem.h>
#include    <CfgReader.h>
#include    <find-settings.h>

#include    <QSlider>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
const   QString GraphSettingsWindow::WIDTH = "Width";
const   QString GraphSettingsWindow::HEIGHT = "Height";
const   QString GraphSettingsWindow::FULLSCREEN = "FullScreen";
const   QString GraphSettingsWindow::FOV_Y = "FovY";
const   QString GraphSettingsWindow::ZNEAR = "zNear";
const   QString GraphSettingsWindow::ZFAR = "zFar";
const   QString GraphSettingsWindow::SCREEN_NUM = "ScreenNumber";
const   QString GraphSettingsWindow::WIN_DECOR = "WindowDecoration";
const   QString GraphSettingsWindow::DOUBLE_BUFF = "DoubleBuffer";
const   QString GraphSettingsWindow::VSYNC = "VSync";
const   QString GraphSettingsWindow::NOTIFY_LEVEL = "NofifyLevel";
const   QString GraphSettingsWindow::VIEW_DIST = "ViewDistance";
const   QString GraphSettingsWindow::MAX_FPS = "MaxFPS";
const   QString GraphSettingsWindow::PHYSICAL_DEVICE = "PhysicalDevice";
const   QString GraphSettingsWindow::PHYSICAL_DEVICE_VENDOR_ID = "PhysicalDeviceVendorID";
const   QString GraphSettingsWindow::PHYSICAL_DEVICE_DEVICE_ID = "PhysicalDeviceDeviceID";
const   QString GraphSettingsWindow::SAMPLES = "Samples";
const   QString GraphSettingsWindow::DEPTH_FORMAT = "depthFormat";
const   QString GraphSettingsWindow::SHADOW = "Shadow";
const   QString GraphSettingsWindow::SHADOWS_PRESET = "ShadowsPreset";
const   QString GraphSettingsWindow::SHADOW_DISTANCE = "ShadowDistance";
const   QString GraphSettingsWindow::SHADOW_CASCADE = "ShadowCascade";
const   QString GraphSettingsWindow::SHADOW_RESOLUTION = "ShadowResolution";

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
GraphSettingsWindow::GraphSettingsWindow(QWidget *parent) : QMainWindow(parent)
    , ui(new Ui::GraphSettingsWindow)
{
    ui->setupUi(this);

    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);

    connect(ui->pbGraphApply, &QPushButton::released,
            this, &GraphSettingsWindow::slotApplySettings);

    connect(ui->pbGraphCancel, &QPushButton::released,
            this, &GraphSettingsWindow::slotCancelSettings);

    connect(ui->cbWindowDecoration, &QCheckBox::stateChanged, this, [this](int){
        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->cbFullScreenMode, &QCheckBox::stateChanged, this, [this](int){
        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->sbWindowWidth, &QSpinBox::valueChanged, this, [this](int){
        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->sbWindowHeight, &QSpinBox::valueChanged, this, [this](int){
        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->cbLimitFPS, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState state){

        ui->pbGraphApply->setEnabled(true);
        ui->sbMaxFPS->setEnabled(state == Qt::Checked);
    });

    connect(ui->sbMaxFPS, &QSpinBox::valueChanged, this, [this](int){
        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->sbViewDistance, &QSpinBox::valueChanged, this, [this](int){
        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->sbDisplayNumber, &QSpinBox::valueChanged, this, [this](int){
        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->hsMSAA, &QSlider::valueChanged, this, [this](int){
        ui->pbGraphApply->setEnabled(true);
        ui->lMSAA->setText(QString("%1x").arg((1 << ui->hsMSAA->value())));
    });

    loadGraphicsSettings("settings");

    connect(ui->cbListGPU, &QComboBox::currentIndexChanged,
            this, &GraphSettingsWindow::slotOnChangeCurrentGPU);

    ui->cbSwadowsQuality->addItem(tr("Low"));
    ui->cbSwadowsQuality->addItem(tr("Medium"));
    ui->cbSwadowsQuality->addItem(tr("High"));
    ui->cbSwadowsQuality->addItem(tr("Ultra"));
    ui->cbSwadowsQuality->addItem(tr("Custom"));

    ui->cbShadowsMap->addItem(tr("Low"));
    ui->cbShadowsMap->addItem(tr("Medium"));
    ui->cbShadowsMap->addItem(tr("High"));

    connect(ui->cbSwadowsQuality, &QComboBox::currentIndexChanged, this, [this](int idx){

        if (idx < shadowsPresets.size())
        {
            ulockShadowsSettings(ui, false);
            auto sp = shadowsPresets[idx];

            ui->cbShadowsMap->setCurrentIndex(sp.resolution_idx);
            ui->hsShadowsCascades->setValue(sp.cascades);
            ui->hsShadowsDistance->setValue(sp.distanse);
        }
        else
        {
            ulockShadowsSettings(ui, true);
        }

        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->cbShowShadows, &QCheckBox::stateChanged, this, [this](int){

        if (ui->cbShowShadows->checkState() == Qt::CheckState::Checked)
        {
            ui->cbSwadowsQuality->setEnabled(true);
        }
        else
        {
            ui->cbSwadowsQuality->setEnabled(false);
        }

        ui->pbGraphApply->setEnabled(true);
    });

    connect(ui->hsShadowsCascades, &QSlider::valueChanged, this, [this](int idx){
        ui->lShadowsCascades->setText(QString("%1").arg(idx));
    });

    connect(ui->hsShadowsDistance, &QSlider::valueChanged, this, [this](int idx){
        ui->lShadowsDistance->setText(QString("%1").arg(idx));
    });

    connect(ui->cbShadowsMap, &QComboBox::currentIndexChanged, this, [this](int idx){

        if (idx > 0 && idx < shadowMapResolution.size())
        {
            auto resolution = shadowMapResolution[idx];
            changeSetting(SHADOW_RESOLUTION, fd_list, resolution);
        }
    });
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
GraphSettingsWindow::~GraphSettingsWindow()
{
    delete ui;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::setSettingsGPU(const gpus_info_list_t &gpus_info)
{
    this->gpus_info = gpus_info;

    if (gpus_info.empty())
    {
        return;
    }

    // Выбираем самый производительный GPU из найденных в качестве текущего
    int max_score = 0;
    int best_gpu_idx = -1;

    for (size_t i = 0; i < gpus_info.size(); ++i)
    {
        auto &gpu_info = gpus_info[i];

        if (gpu_info.score > max_score)
        {
            max_score = gpu_info.score;
            best_gpu_idx = i;
        }

        ui->cbListGPU->addItem(gpu_info.deviceName);
    }

    // Если видюха еще не настраивалась никогда
    if (current_gpu_idx == -1)
    {
        // выбираем лючшую из найденных
        ui->cbListGPU->setCurrentIndex(best_gpu_idx);
        current_gpu_idx = best_gpu_idx;

        setDefaultSettingsForChangedGPU(current_gpu_idx);

        // Сохраняем настройки
        saveGraphSettings(fd_list);
    }
    else
    {
        // Пытаемся найти GPU по аппаратному ID из конфига
        int saved_vendor_id = 0;
        int saved_device_id = 0;

        for (const auto& field : fd_list)
        {
            if (field.first == PHYSICAL_DEVICE_VENDOR_ID)
                saved_vendor_id = field.second.toInt();
            if (field.first == PHYSICAL_DEVICE_DEVICE_ID)
                saved_device_id = field.second.toInt();
        }

        int matched_idx = -1;
        if (saved_vendor_id != 0 && saved_device_id != 0)
        {
            for (size_t i = 0; i < gpus_info.size(); ++i)
            {
                if (gpus_info[i].vendorID == static_cast<uint32_t>(saved_vendor_id) &&
                    gpus_info[i].deviceID == static_cast<uint32_t>(saved_device_id))
                {
                    matched_idx = static_cast<int>(i);
                    break;
                }
            }
        }

        if (matched_idx >= 0)
        {
            current_gpu_idx = matched_idx;
        }
        else if (current_gpu_idx >= 0 && current_gpu_idx < static_cast<int>(gpus_info.size()))
        {
            // Fallback на старый индекс, если не нашли по ID
        }
        else
        {
            current_gpu_idx = best_gpu_idx;
        }

        ui->cbListGPU->setCurrentIndex(current_gpu_idx);

        auto &gpu_info = gpus_info[current_gpu_idx];

        // Устанавливаем максимальный уровень сглаживания MSAA который обеспечивает GPU
        int s = qRound(std::log2(gpu_info.framebufferColorSamplesCounts));
        ui->hsMSAA->setMaximum(s);
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::loadGraphicsSettings(QString file_name)
{
    FileSystem &fs = FileSystem::getInstance();
    QString config_dir = QString(fs.getConfigDir().c_str());

    settings_path = config_dir + fs.separator() + file_name + ".xml";

    QString secName = "Viewer";

    CfgReader   cfg;

    fd_list.clear();

    if (cfg.load(settings_path))
    {
        int width = 0;
        cfg.getInt(secName, WIDTH, width);
        fd_list.append(QPair<QString, QVariant>(WIDTH, width));

        int height = 0;
        cfg.getInt(secName, HEIGHT, height);
        fd_list.append(QPair<QString, QVariant>(HEIGHT, height));

        int fullscreen = 0;
        cfg.getInt(secName, FULLSCREEN, fullscreen);
        fd_list.append(QPair<QString, QVariant>(FULLSCREEN, fullscreen));

        double fovY = 0;
        cfg.getDouble(secName, FOV_Y, fovY);
        fd_list.append(QPair<QString, QVariant>(FOV_Y, fovY));

        double zNear = 0;
        cfg.getDouble(secName, ZNEAR, zNear);
        fd_list.append(QPair<QString, QVariant>(ZNEAR, zNear));

        double zFar = 0;
        cfg.getDouble(secName, ZFAR, zFar);
        fd_list.append(QPair<QString, QVariant>(ZFAR, zFar));

        int screen_num = 0;
        cfg.getInt(secName, SCREEN_NUM, screen_num);
        fd_list.append(QPair<QString, QVariant>(SCREEN_NUM, screen_num));

        int win_decor = 0;
        cfg.getInt(secName, WIN_DECOR, win_decor);
        fd_list.append(QPair<QString, QVariant>(WIN_DECOR, win_decor));

        int double_buff = 0;
        cfg.getInt(secName, DOUBLE_BUFF, double_buff);
        fd_list.append(QPair<QString, QVariant>(DOUBLE_BUFF, double_buff));

        int vsync = 0;
        cfg.getInt(secName, VSYNC, vsync);
        fd_list.append(QPair<QString, QVariant>(VSYNC, vsync));

        int max_fps = 0;
        cfg.getInt(secName, MAX_FPS, max_fps);
        fd_list.append(QPair<QString, QVariant>(MAX_FPS, max_fps));

        cfg.getInt(secName, PHYSICAL_DEVICE, current_gpu_idx);
        fd_list.append(QPair<QString, QVariant>(PHYSICAL_DEVICE, current_gpu_idx));

        {
            int tmp = 0;
            cfg.getInt(secName, PHYSICAL_DEVICE_VENDOR_ID, tmp);
            fd_list.append(QPair<QString, QVariant>(PHYSICAL_DEVICE_VENDOR_ID, tmp));
        }
        {
            int tmp = 0;
            cfg.getInt(secName, PHYSICAL_DEVICE_DEVICE_ID, tmp);
            fd_list.append(QPair<QString, QVariant>(PHYSICAL_DEVICE_DEVICE_ID, tmp));
        }

        double view_dist = 0;
        cfg.getDouble(secName, VIEW_DIST, view_dist);
        fd_list.append(QPair<QString, QVariant>(VIEW_DIST, view_dist));

        int samples = 0;
        cfg.getInt(secName, SAMPLES, samples);
        fd_list.append(QPair<QString, QVariant>(SAMPLES, samples));

        int depthFormat = 0;
        cfg.getInt(secName, DEPTH_FORMAT, depthFormat);
        fd_list.append(QPair<QString, QVariant>(DEPTH_FORMAT, depthFormat));

        bool shadow = false;
        cfg.getBool(secName, SHADOW, shadow);
        fd_list.append(QPair<QString, QVariant>(SHADOW, shadow));

        int shadows_preset = 0;
        cfg.getInt(secName, SHADOWS_PRESET, shadows_preset);
        fd_list.append(QPair<QString, QVariant>(SHADOWS_PRESET, shadows_preset));

        double shadow_dist = 0;
        cfg.getDouble(secName, SHADOW_DISTANCE, shadow_dist);
        fd_list.append(QPair<QString, QVariant>(SHADOW_DISTANCE, qRound(shadow_dist)));

        int shadows_cascade = 0;
        cfg.getInt(secName, SHADOW_CASCADE, shadows_cascade);
        fd_list.append(QPair<QString, QVariant>(SHADOW_CASCADE, shadows_cascade));

        int shadows_resolution = 0;
        cfg.getInt(secName, SHADOW_RESOLUTION, shadows_resolution);
        fd_list.append(QPair<QString, QVariant>(SHADOW_RESOLUTION, shadows_resolution));

        updateGraphSettings(fd_list, ui);
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::ulockShadowsSettings(Ui::GraphSettingsWindow *ui, bool lock)
{
    ui->cbShadowsMap->setEnabled(lock);
    ui->hsShadowsCascades->setEnabled(lock);
    ui->hsShadowsDistance->setEnabled(lock);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::updateGraphSettings(FieldsDataList &fd_list, Ui::GraphSettingsWindow *ui)
{
    ui->sbWindowWidth->setValue(findSetting(WIDTH, fd_list)->toInt());
    ui->sbWindowHeight->setValue(findSetting(HEIGHT, fd_list)->toInt());

    ui->cbFullScreenMode->setCheckState(
        *findSetting(FULLSCREEN, fd_list) == 1
            ? Qt::CheckState::Checked
            : Qt::CheckState::Unchecked);

    ui->cbWindowDecoration->setCheckState(
        *findSetting(WIN_DECOR, fd_list) == 1
            ? Qt::CheckState::Checked
            : Qt::CheckState::Unchecked);

    ui->cbLimitFPS->setCheckState(
        *findSetting(VSYNC, fd_list) == 1
            ? Qt::CheckState::Unchecked
            : Qt::CheckState::Checked);

    ui->sbMaxFPS->setValue(findSetting(MAX_FPS, fd_list)->toInt());

    ui->cbListGPU->setCurrentIndex(findSetting(PHYSICAL_DEVICE, fd_list)->toInt());

    ui->sbDisplayNumber->setValue(findSetting(SCREEN_NUM, fd_list)->toInt());

    ui->sbViewDistance->setValue(findSetting(VIEW_DIST, fd_list)->toInt());

    int samples = findSetting(SAMPLES, fd_list)->toInt();
    int s = qRound(std::log2(samples));
    ui->hsMSAA->setValue(s);

    bool shadow = findSetting(SHADOW, fd_list)->toBool();
    shadow ? ui->cbShowShadows->setCheckState(Qt::CheckState::Checked) : ui->cbShowShadows->setCheckState(Qt::CheckState::Unchecked);
    ui->cbSwadowsQuality->setEnabled(true);

    int shadows_preset = findSetting(SHADOWS_PRESET, fd_list)->toInt();

    if (shadows_preset > 0 && shadows_preset < ui->cbSwadowsQuality->count())
    {
        ui->cbSwadowsQuality->setCurrentIndex(shadows_preset);
    }

    if (shadows_preset >= shadowsPresets.size())
    {
        ulockShadowsSettings(ui, true);
    }
    else
    {
        ulockShadowsSettings(ui, false);
    }

    for (size_t i = 0; i < shadowMapResolution.size(); ++i)
    {
        if (shadowMapResolution[i] == findSetting(SHADOW_RESOLUTION, fd_list)->toInt())
        {
            ui->cbShadowsMap->setCurrentIndex(i);
        }
    }

    ui->hsShadowsCascades->setValue(findSetting(SHADOW_CASCADE, fd_list)->toInt());
    ui->lShadowsCascades->setText(QString("%1").arg(ui->hsShadowsCascades->value()));

    ui->hsShadowsDistance->setValue(findSetting(SHADOW_DISTANCE, fd_list)->toInt());
    ui->lShadowsDistance->setText(QString("%2").arg(ui->hsShadowsDistance->value()));

    ui->pbGraphApply->setEnabled(false);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::applyGraphSettings(FieldsDataList &fd_list,
                                             Ui::GraphSettingsWindow *ui)
{
    changeSetting(WIDTH, fd_list, ui->sbWindowWidth->value());
    changeSetting(HEIGHT, fd_list, ui->sbWindowHeight->value());

    if (ui->cbFullScreenMode->checkState() == Qt::CheckState::Checked)
    {
        changeSetting(FULLSCREEN, fd_list, 1);
    }
    else
    {
        changeSetting(FULLSCREEN, fd_list, 0);
    }

    if (ui->cbLimitFPS->checkState() == Qt::CheckState::Checked)
    {
        changeSetting(VSYNC, fd_list, 0);
    }
    else
    {
        changeSetting(VSYNC, fd_list, 1);
    }

    changeSetting(MAX_FPS, fd_list, ui->sbMaxFPS->value());
    changeSetting(PHYSICAL_DEVICE, fd_list, ui->cbListGPU->currentIndex());

    int gpu_idx = ui->cbListGPU->currentIndex();
    if (gpu_idx >= 0 && gpu_idx < static_cast<int>(gpus_info.size()))
    {
        const auto &gpu_info = gpus_info[gpu_idx];
        const auto vendorID = static_cast<std::uint32_t>(gpu_info.vendorID);
        const auto deviceID = static_cast<std::uint32_t>(gpu_info.deviceID);

        changeSetting(PHYSICAL_DEVICE_VENDOR_ID, fd_list, vendorID);
        changeSetting(PHYSICAL_DEVICE_DEVICE_ID, fd_list, deviceID);
    }

    if (ui->cbWindowDecoration->checkState() == Qt::CheckState::Checked)
    {
        changeSetting(WIN_DECOR, fd_list, 1);
    }
    else
    {
        changeSetting(WIN_DECOR, fd_list, 0);
    }

    changeSetting(SCREEN_NUM, fd_list, ui->sbDisplayNumber->value());
    changeSetting(VIEW_DIST, fd_list, ui->sbViewDistance->value());

    int samples = (1 << ui->hsMSAA->value());
    changeSetting(SAMPLES, fd_list, samples);

    changeSetting(SHADOW, fd_list, ui->cbShowShadows->checkState() == Qt::CheckState::Checked ? true : false);
    changeSetting(SHADOW_RESOLUTION, fd_list, shadowMapResolution[ui->cbShadowsMap->currentIndex()]);
    changeSetting(SHADOW_CASCADE, fd_list, ui->hsShadowsCascades->value());
    changeSetting(SHADOW_DISTANCE, fd_list, ui->hsShadowsDistance->value());
    changeSetting(SHADOWS_PRESET, fd_list, ui->cbSwadowsQuality->currentIndex());
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::saveGraphSettings(FieldsDataList &fd_list)
{
    CfgEditor editor;

    editor.editFile(settings_path, "Viewer", fd_list);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);

    loadGraphicsSettings("settings");
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::setDefaultSettingsForChangedGPU(int gpu_idx)
{
    auto &gpu_info = gpus_info[gpu_idx];

    applyGraphSettings(fd_list, ui);
    updateGraphSettings(fd_list, ui);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::slotOnChangeCurrentGPU(int idx)
{
    setDefaultSettingsForChangedGPU(idx);
    ui->pbGraphApply->setEnabled(true);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::slotApplySettings()
{
    applyGraphSettings(fd_list, ui);

    updateGraphSettings(fd_list, ui);

    ui->pbGraphApply->setEnabled(false);

    saveGraphSettings(fd_list);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void GraphSettingsWindow::slotCancelSettings()
{
    updateGraphSettings(fd_list, ui);
    ui->pbGraphApply->setEnabled(false);
    this->hide();
}
