#pragma once
#include <sstream>
#include <iostream>
#include <deque>
#include <vector>
#include <list>
#include <string>
#include <stdexcept>
#include <fstream>
#include <utility>
#include <optional>

class Track {
private:
    size_t id_{0};
    std::string title_{};
    std::vector<std::string> singers_;
    size_t duration_{0};

public:
    Track(size_t id, std::string title, std::vector<std::string> singers, size_t duration)
        : id_(id), title_(title), singers_(singers), duration_(duration) {
        if (title_.empty())
            throw std::invalid_argument("Wrong title");
        if (singers_.empty())
            throw std::invalid_argument("Wrong singers");
        for (auto& singer : singers_) {
            if (singer.empty())
                throw std::invalid_argument("Wrong singer");
        }
        if (duration_ == 0)
            throw std::invalid_argument("Wrong duration");
    };

    size_t GetId() const {
        return id_;
    }
    std::string GetTitle() const {
        return title_;
    }
    std::vector<std::string> GetSingers() const {
        return singers_;
    }
    size_t GetDuration() const {
        return duration_;
    }
    std::string GetFormatedDuration() const {
        size_t minutes = duration_ / 60;
        size_t seconds = duration_ % 60;
        std::string formatedDuration =
            std::to_string(minutes) + ':' + ((seconds < 10) ? "0" : "") + std::to_string(seconds);
        return formatedDuration;
    }

    bool operator==(const Track& other) const{
        return id_ == other.id_;
    }
    bool operator!=(const Track& other) const{
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& out, const Track& t) {
        out << "[ID: " << t.id_ << "] \"" << t.title_ << "\" - ";
        bool isFirst{true};
        for (const auto& singer : t.singers_) {
            if (!isFirst) {
                out << ", ";
            }
            out << singer;
            isFirst = false;
        }
        out << " (" << t.GetFormatedDuration() << ")";
        return out;
    }
};

class MusicManager {
public:
    explicit MusicManager(size_t max_history_size = 10, size_t save_interval = 3)
        : max_history_size_(max_history_size),
          save_interval_(save_interval){
        if (max_history_size_ < 1)
            throw std::invalid_argument("max_history_size must be > 0");
        if (save_interval_ < 1) 
            throw std::invalid_argument("save_interval must be > 0");
          };

    void AddToPlaylist(const std::string& title, const std::vector<std::string>& singers,
                             size_t duration);
    void PlayTrack(size_t index);
    void SkipForward(size_t skip);
    void SkipBackward(size_t skip);
    void SwapTracks(size_t index1, size_t index2);
    void AddPlayNext(size_t index);
    void AddPlayEnd(size_t index);
    void PlayNext();
    void RemoveFromHistoryId(size_t track_id);

    const std::optional<Track>& GetCurrentTrack() const {
        return current_track_;
    }
    const std::vector<Track>& GetPlaylist() const {
        return playlist_;
    }
    const std::deque<Track>& GetPlayNext() const {
        return play_next_;
    }
    const std::list<Track>& GetHistory() const {
        return history_;
    }

private:
    size_t trackId_{0};
    std::vector<Track> playlist_;
    std::deque<Track> play_next_;
    std::list<Track> history_;
    size_t max_history_size_;
    size_t save_interval_;
    size_t history_added_count_{0};
    std::string history_file_{"history.txt"};
    
    std::optional<size_t> current_index_playlist_;
    std::optional<Track> current_track_;

    void SaveHistoryToFile() const;
    void AddToHistory(const Track& t);

};