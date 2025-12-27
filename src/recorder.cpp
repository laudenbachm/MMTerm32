#include "../include/recorder.h"

Recorder::Recorder() : recording(false), playingBack(false) {
}

Recorder::~Recorder() {
    StopRecording();
    StopPlayback();
}

bool Recorder::StartRecording(const std::string& filename) {
    if (recording) {
        StopRecording();
    }

    recordFile.open(filename, std::ios::out | std::ios::trunc);
    if (!recordFile.is_open()) {
        return false;
    }

    recording = true;
    currentFilename = filename;
    return true;
}

void Recorder::StopRecording() {
    if (recording) {
        recordFile.close();
        recording = false;
    }
}

void Recorder::RecordLine(const std::string& line) {
    if (recording && recordFile.is_open()) {
        recordFile << line << std::endl;
        recordFile.flush();
    }
}

bool Recorder::StartPlayback(const std::string& filename) {
    if (playingBack) {
        StopPlayback();
    }

    playbackFile.open(filename, std::ios::in);
    if (!playbackFile.is_open()) {
        return false;
    }

    playingBack = true;
    currentFilename = filename;
    return true;
}

void Recorder::StopPlayback() {
    if (playingBack) {
        playbackFile.close();
        playingBack = false;
    }
}

std::string Recorder::GetNextLine() {
    if (!playingBack || !playbackFile.is_open()) {
        return "";
    }

    std::string line;
    if (std::getline(playbackFile, line)) {
        return line;
    }

    // End of file
    StopPlayback();
    return "";
}

bool Recorder::HasMoreLines() {
    return playingBack && playbackFile.is_open() && !playbackFile.eof();
}
