#ifndef MOLESETTINGS_H
#define MOLESETTINGS_H

#include <QDialog>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QFormLayout>
#include <QHBoxLayout>

class MoleSettings : public QDialog
{
    Q_OBJECT

public:
    explicit MoleSettings(QWidget* parent = nullptr);

    int getGameDuration() const;
    int getMoleInterval() const;
    int getStayDuration() const;

private slots:
    void applySettings();
    void resetToDefault();

private:
    void setupUI();

    QSpinBox* gameDurationSpin;
    QSpinBox* moleIntervalSpin;
    QSpinBox* stayDurationSpin;
    QPushButton* okButton;
    QPushButton* cancelButton;
    QPushButton* defaultButton;
};

#endif // MOLESETTINGS_H