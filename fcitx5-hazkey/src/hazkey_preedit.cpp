#include "hazkey_preedit.h"

namespace fcitx {

std::string HazkeyPreedit::text() const {
    if (ic_->capabilityFlags().test(CapabilityFlag::Preedit)) {
        return ic_->inputPanel().clientPreedit().toString();
    } else {
        return ic_->inputPanel().preedit().toString();
    }
}

void HazkeyPreedit::setPreedit(Text text) {
    if (ic_->capabilityFlags().test(CapabilityFlag::Preedit)) {
        ic_->inputPanel().setClientPreedit(text);
    } else {
        ic_->inputPanel().setPreedit(text);
    }
}

void HazkeyPreedit::setSimplePreeditHighlighted(const std::string &text) {
    std::vector<std::string> texts = {text};
    setMultiSegmentPreedit(texts, 0);
}

void HazkeyPreedit::setSimplePreedit(const std::string &text) {
    std::vector<std::string> texts = {text};
    setMultiSegmentPreedit(texts, -1);
}

void HazkeyPreedit::setMultiSegmentPreedit(std::vector<std::string> &texts,
                                           int cursorSegment = 0) {
    auto preedit = Text();
    for (int i = 0; size_t(i) < texts.size(); i++) {
        if (i < cursorSegment) {
            preedit.append(texts[i], TextFormatFlag::NoFlag);
        } else if (i == cursorSegment) {
            preedit.setCursor(preedit.textLength());
            preedit.append(texts[i], TextFormatFlag::HighLight);
            continue;
        } else {
            preedit.append(texts[i], TextFormatFlag::Underline);
        }
    }
    setPreedit(preedit);
}

void HazkeyPreedit::commitPreedit() {
    std::string text;
    if (ic_->capabilityFlags().test(CapabilityFlag::Preedit)) {
        text = ic_->inputPanel().clientPreedit().toStringForCommit();
    } else {
        text = ic_->inputPanel().preedit().toStringForCommit();
    }

    if (text.empty()) {
        return;
    }

    ic_->commitString(text);
}

}  // namespace fcitx
