#pragma once
#include <string>

class AudioRecorder {
public:
    AudioRecorder();
    void StartRecording();
    void StopRecording();
    bool IsRecording() const;
    std::string GetLastRecordingPath() const;

private:
    bool isRecording_ = false;
    std::string lastRecordingPath_;
};
