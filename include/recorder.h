#ifndef MMTERM_RECORDER_H
#define MMTERM_RECORDER_H

#include "common.h"
#include <fstream>

class Recorder {
public:
    Recorder();
    ~Recorder();

    // Recording
    bool StartRecording(const std::string& filename);
    void StopRecording();
    bool IsRecording() const { return recording; }
    void RecordLine(const std::string& line);

    // Playback
    bool StartPlayback(const std::string& filename);
    void StopPlayback();
    bool IsPlayingBack() const { return playingBack; }
    std::string GetNextLine();
    bool HasMoreLines();

private:
    bool recording;
    bool playingBack;
    std::ofstream recordFile;
    std::ifstream playbackFile;
    std::string currentFilename;
};

#endif // MMTERM_RECORDER_H
