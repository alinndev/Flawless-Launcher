// SPDX-License-Identifier: GPL-3.0-only
// Flawless Launcher: black and red space theme (fork of Prism Launcher, not affiliated with it)
#pragma once

#include "FusionTheme.h"

class FlawlessTheme : public FusionTheme {
   public:
    virtual ~FlawlessTheme() {}

    QString id() override;
    QString name() override;
    QString tooltip() override;
    bool hasStyleSheet() override;
    QString appStyleSheet() override;
    QPalette colorScheme() override;
    double fadeAmount() override;
    QColor fadeColor() override;
};
