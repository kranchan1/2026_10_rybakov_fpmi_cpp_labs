#include "music_app.h"

void LoadTracks(MusicManager& m, const std::string& filename) {
    std::ifstream fin(filename);
    if (!fin.is_open())
        throw std::runtime_error("Cannot open " + filename);

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty())
            continue;

        std::istringstream ss(line);
        std::string title, singers_str, dur_str;
        std::getline(ss, title, ';');
        std::getline(ss, singers_str, ';');
        std::getline(ss, dur_str);

        std::vector<std::string> singers;
        std::istringstream singers_ss(singers_str);
        std::string singer;
        while (std::getline(singers_ss, singer, ',')) {
            singers.push_back(singer);
        }

        m.AddToPlaylist(title, singers, std::stoull(dur_str));
    }
}

void Print(const MusicManager& m) {
    std::cout << "\nNow playing: ";
    if (m.GetCurrentTrack())
        std::cout << *m.GetCurrentTrack() << '\n';
    else
        std::cout << "nothing\n";

    std::cout << "Playlist:\n";
    for (const auto& t : m.GetPlaylist())
        std::cout << "  " << t << '\n';

    std::cout << "Play Next:\n";
    for (const auto& t : m.GetPlayNext())
        std::cout << "  " << t << '\n';

    std::cout << "History:\n";
    for (const auto& t : m.GetHistory())
        std::cout << "  " << t << '\n';
}

int main() {
    try {
        MusicManager m(4, 3);
        LoadTracks(m, "tracks.txt");

        m.PlayTrack(1);
        m.SkipForward(2);
        m.SkipBackward(1);
        m.SwapTracks(1, 2);

        m.AddPlayEnd(5);
        m.AddPlayNext(4);
        Print(m);

        m.PlayNext();
        m.PlayNext();
        m.PlayNext();

        Print(m);

        m.RemoveFromHistoryId(3);
        Print(m);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }
    return 0;
}