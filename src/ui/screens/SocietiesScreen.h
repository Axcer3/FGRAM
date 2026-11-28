
#pragma once

#include "ui/Screen.h"
#include "ui/widgets/ListView.h"

class SocietiesScreen : public Screen {
public:
    explicit SocietiesScreen(AppContext& ctx);

    std::string title() const override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    ListView list_;
};
