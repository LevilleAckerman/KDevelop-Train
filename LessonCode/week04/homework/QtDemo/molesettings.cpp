#include "molesettings.h"

MoleSettings::MoleSettings(QWidget* parent)
    : QDialog(parent)
{
    setupUI();
    setWindowTitle("功能设置");
    setFixedSize(300, 200);
}

void MoleSettings::setupUI()
{
    QFormLayout* formLayout = new QFormLayout(this);

    // Create spin boxes
    gameDurationSpin = new QSpinBox(this);
    gameDurationSpin->setRange(1, 300); // 1 second to 5 minutes
    gameDurationSpin->setValue(60);
    gameDurationSpin->setSuffix(" 秒");

    moleIntervalSpin = new QSpinBox(this);
    moleIntervalSpin->setRange(1, 10);
    moleIntervalSpin->setValue(2);
    moleIntervalSpin->setSuffix(" 秒");

    stayDurationSpin = new QSpinBox(this);
    stayDurationSpin->setRange(1, 10);
    stayDurationSpin->setValue(3);
    stayDurationSpin->setSuffix(" 秒");

    // Create buttons
    okButton = new QPushButton("确定", this);
    cancelButton = new QPushButton("取消", this);
    defaultButton = new QPushButton("默认", this);

    // Layout
    formLayout->addRow("游戏时间:", gameDurationSpin);
    formLayout->addRow("老鼠出现间隔:", moleIntervalSpin);
    formLayout->addRow("停留时间:", stayDurationSpin);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(defaultButton);

    formLayout->addRow(buttonLayout);

    // Connect signals and slots
    connect(okButton, &QPushButton::clicked, this, &MoleSettings::applySettings);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(defaultButton, &QPushButton::clicked, this, &MoleSettings::resetToDefault);
}

int MoleSettings::getGameDuration() const
{
    return gameDurationSpin->value();
}

int MoleSettings::getMoleInterval() const
{
    return moleIntervalSpin->value();
}

int MoleSettings::getStayDuration() const
{
    return stayDurationSpin->value();
}

void MoleSettings::applySettings()
{
    accept();
}

void MoleSettings::resetToDefault()
{
    gameDurationSpin->setValue(60);
    moleIntervalSpin->setValue(2);
    stayDurationSpin->setValue(3);
}