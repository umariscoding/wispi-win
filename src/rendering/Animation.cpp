#include "Animation.hpp"
Animation::Animation() {}
void Animation::Update(float deltaTime) {}
float Animation::GetOpacity() const { return 1.0f; }
void Animation::SetActive(bool active) { active_ = active; }
