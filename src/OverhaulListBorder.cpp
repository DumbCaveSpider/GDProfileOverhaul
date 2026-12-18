#include "OverhaulListBorder.hpp"

// PO-listBorder.png (1417 x 88) is the top edge: the bar, the rounded corners (about 64 px wide, 56 px tall) and
// straight legs below them down to the bottom of the image. It is white so the tint is the exact border color.
// Measured in source pixels and turned into fractions of the frame, so the hd / uhd sheets line up.
static constexpr float kSourceWidth = 1417.f;
static constexpr float kSourceHeight = 88.f;
static constexpr float kCornerWidth = 64.f;
static constexpr float kCornerHeight = 56.f;

OverhaulListBorder* OverhaulListBorder::create(CCSize const& size, ccColor3B const& borderColor, ccColor4B const& bgColor) {
    auto ret = new OverhaulListBorder();
    if (ret->init(size, borderColor, bgColor)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool OverhaulListBorder::init(CCSize const& size, ccColor3B const& borderColor, ccColor4B const& bgColor) {
    if (!CCNode::init()) return false;

    m_bgColor = bgColor;

    auto frameName = "PO-listBorder.png"_spr;
    auto frame = CCSpriteFrameCache::get()->spriteFrameByName(frameName);
    if (!frame) return false;

    auto frameSize = frame->getOriginalSize();
    float cornerWidth = kCornerWidth * frameSize.width / kSourceWidth;
    float cornerHeight = kCornerHeight * frameSize.height / kSourceHeight;
    NineSlice::Insets insets{cornerHeight, cornerWidth, 0.f, cornerWidth};

    m_top = NineSlice::createWithSpriteFrameName(frameName, insets);
    m_bottom = NineSlice::createWithSpriteFrameName(frameName, insets);
    if (!m_top || !m_bottom) return false;

    m_top->setAnchorPoint({0.5f, 1.f});
    m_bottom->setAnchorPoint({0.5f, 1.f});
    m_bottom->setScaleY(-1.f);

    m_border = CCNode::create();
    m_border->setAnchorPoint({0.5f, 0.5f});
    m_border->addChild(m_top);
    m_border->addChild(m_bottom);
    this->addChild(m_border);

    this->setBorderColor(borderColor);
    this->setAnchorPoint({0.5f, 0.5f});
    this->setContentSize(size);
    return true;
}

void OverhaulListBorder::setContentSize(CCSize const& size) {
    CCNode::setContentSize(size);
    this->updateBorder();
}

void OverhaulListBorder::updateBorder() {
    if (!m_border || !m_top || !m_bottom) return;

    auto size = m_obContentSize;
    CCSize borderSize{size.width + m_borderPadding.width, size.height + m_borderPadding.height};
    m_border->setContentSize(borderSize);
    m_border->setPosition(size / 2.f);

    // each half covers half the border and they meet on the straight legs, so nothing overlaps
    CCSize half{borderSize.width, borderSize.height / 2.f};
    m_top->setContentSize(half);
    m_bottom->setContentSize(half);
    m_top->setPosition({borderSize.width / 2.f, borderSize.height});
    m_bottom->setPosition({borderSize.width / 2.f, 0.f});
}

void OverhaulListBorder::setBorderColor(ccColor3B const& color) {
    m_borderColor = color;
    if (m_top) m_top->setColor(color);
    if (m_bottom) m_bottom->setColor(color);
}

ccColor3B const& OverhaulListBorder::getBorderColor() const {
    return m_borderColor;
}

ccColor4B const& OverhaulListBorder::getBgColor() const {
    return m_bgColor;
}

void OverhaulListBorder::setBorderPadding(CCSize const& padding) {
    m_borderPadding = padding;
    this->updateBorder();
}

CCSize const& OverhaulListBorder::getBorderPadding() const {
    return m_borderPadding;
}

CCNode* OverhaulListBorder::getBorder() const {
    return m_border;
}

NineSlice* OverhaulListBorder::getTop() const {
    return m_top;
}

NineSlice* OverhaulListBorder::getBottom() const {
    return m_bottom;
}
