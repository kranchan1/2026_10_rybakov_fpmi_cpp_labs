#include "music_app.h"


void MusicManager::AddToHistory(const Track& t) {
    history_.push_front(t);
    history_added_count_++;
    if (history_.size() > max_history_size_) {
        history_.pop_back();
    }
    if (history_added_count_ % save_interval_ == 0) {
        SaveHistoryToFile();
    }
}

void MusicManager::SaveHistoryToFile() const {
    std::ofstream fout{history_file_};
    if (!fout.is_open()) {
        throw std::runtime_error("could not open history.txt");
    }
    bool isFirst{true};
    for (const auto& t : history_) {
        if (!isFirst)
            fout << '\n';
        fout << t;
        isFirst = false;
    }
}

void MusicManager::AddToPlaylist(const std::string& title, const std::vector<std::string>& singers, size_t duration) {
    Track new_track = {trackId_, title, singers, duration};
    playlist_.push_back(new_track);
    ++trackId_;
}

void MusicManager::PlayTrack(size_t index) {
    if (index == 0)
        throw std::invalid_argument("index starts from 1");
    --index;
    current_track_ = playlist_.at(index);
    current_index_playlist_ = index;
    AddToHistory(current_track_.value());
}

void MusicManager::SkipForward(size_t skip) {
    if (playlist_.empty())
        throw std::logic_error("playlist is empty");
    if (!current_index_playlist_.has_value())
        throw std::logic_error("No play track right now");
    if (skip == 0)
        return;
    size_t current = current_index_playlist_.value();
    size_t new_index = (current + skip) % playlist_.size();
    PlayTrack(new_index + 1);
}

void MusicManager::SkipBackward(size_t skip) {
    if (playlist_.empty())
        throw std::logic_error("playlist is empty");
    if (!current_index_playlist_.has_value())
        throw std::logic_error("No play track right now");
    if (skip == 0)
        return;
    size_t current = current_index_playlist_.value();
    size_t step = skip % playlist_.size();
    size_t new_index = (current + playlist_.size() - step) % playlist_.size();
    PlayTrack(new_index + 1);
}

void MusicManager::SwapTracks(size_t index1, size_t index2) {
    if (index1 == 0 || index2 == 0)
        throw std::invalid_argument("index starts from 1");
    --index1;
    --index2;
    if (index1 >= playlist_.size() || index2 >= playlist_.size())
        throw std::out_of_range("Track index out of range");
    if (index1 == index2) return;
    std::swap(playlist_.at(index1), playlist_.at(index2));
    if (!current_index_playlist_.has_value())
        return;
    if (current_index_playlist_.value() == index1)
        current_index_playlist_ = index2;
    else if (current_index_playlist_.value() == index2)
        current_index_playlist_ = index1;
}

void MusicManager::AddPlayNext(size_t index) {
    if (index == 0)
        throw std::invalid_argument("index starts from 1");
    --index;
    play_next_.push_front(playlist_.at(index));
}

void MusicManager::AddPlayEnd(size_t index) {
    if (index == 0)
        throw std::invalid_argument("index starts from 1");
    --index;
    play_next_.push_back(playlist_.at(index));
}

void MusicManager::PlayNext() {
    if (!play_next_.empty()) {
        Track next = play_next_.front();
        play_next_.pop_front();
        current_track_ = next;
        AddToHistory(next);
        return;
    }
    if (playlist_.empty())
        throw std::logic_error("No next play and playlist is empty");
    if (!current_index_playlist_.has_value()) {
        PlayTrack(1);
    } else {
        SkipForward(1);
    }
}

void MusicManager::RemoveFromHistoryId(size_t track_id) {
    size_t before_remove = history_.size();
    history_.remove_if([track_id](const Track& el) { return el.GetId() == track_id; });
    if (before_remove != history_.size())
        SaveHistoryToFile();
}