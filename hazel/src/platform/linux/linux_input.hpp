#include "Hazel/core/input.hpp"


namespace hazel {


class LinuxInput : public Input {
public:
    LinuxInput() = default;
    virtual bool isKeyPressedImpl(int keycode) override;
    virtual bool isMouseButtonPressedImpl(int button) override;
    virtual std::pair<float, float> getMousePosImpl() override;

};


}
