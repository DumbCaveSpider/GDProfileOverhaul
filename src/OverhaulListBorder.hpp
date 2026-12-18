#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class OverhaulListBorder : public CCNode {
public:
    static OverhaulListBorder* create(
        CCSize const& size,
        ccColor3B const& borderColor = {255, 255, 255},
        ccColor4B const& bgColor = {0, 0, 0, 0}
    );

    void setContentSize(CCSize const& size) override;

    void setBorderColor(ccColor3B const& color);
    ccColor3B const& getBorderColor() const;

    // the list's background color, kept like cue::ListBorder's m_bgColor (nothing is drawn with it here)
    ccColor4B const& getBgColor() const;

    // how much bigger the border is than the content, in total (cue uses {4, 6})
    void setBorderPadding(CCSize const& padding);
    CCSize const& getBorderPadding() const;

    CCNode* getBorder() const;
    NineSlice* getTop() const;
    NineSlice* getBottom() const;

protected:
    bool init(CCSize const& size, ccColor3B const& borderColor, ccColor4B const& bgColor);
    void updateBorder();

    ccColor4B m_bgColor = {0, 0, 0, 0};

private:
    CCNode* m_border = nullptr;
    NineSlice* m_top = nullptr;
    NineSlice* m_bottom = nullptr;
    ccColor3B m_borderColor = {255, 255, 255};
    CCSize m_borderPadding = {4.f, 6.f};
};
