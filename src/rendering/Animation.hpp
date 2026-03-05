#pragma once

class Animation {
public:
    Animation();
    void Update(float deltaTime);
    float GetOpacity() const;
    void SetActive(bool active);

private:
    float elapsed_ = 0.0f;
    bool active_ = false;
};
