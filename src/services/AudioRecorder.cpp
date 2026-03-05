#include "AudioRecorder.hpp"
AudioRecorder::AudioRecorder() {}
void AudioRecorder::StartRecording() { isRecording_ = true; }
void AudioRecorder::StopRecording() { isRecording_ = false; }
bool AudioRecorder::IsRecording() const { return isRecording_; }
std::string AudioRecorder::GetLastRecordingPath() const { return lastRecordingPath_; }
