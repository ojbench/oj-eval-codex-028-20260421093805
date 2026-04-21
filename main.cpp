#include <bits/stdc++.h>
using namespace std;

struct Student {
    string name;
    char gender; // 'M' or 'F'
    int cls;     // class
    int score[9];
    long long avg; // floor of average
};

// Compute floored average
static inline long long calc_avg(const int s[9]){
    long long sum = 0;
    for(int i=0;i<9;++i) sum += s[i];
    return sum/9;
}

struct RankKey {
    long long avg;
    array<int,9> scores;
    string name;
};

struct RankCmp {
    bool operator()(const RankKey &a, const RankKey &b) const {
        if (a.avg != b.avg) return a.avg > b.avg; // higher avg first
        for (int i=0;i<9;++i){
            if (a.scores[i] != b.scores[i]) return a.scores[i] > b.scores[i];
        }
        return a.name < b.name; // lexicographically smaller name first
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, Student> mp;
    bool started = false;

    // ranking structures, only valid/used after START
    set<RankKey, RankCmp> ranking;
    unordered_map<string, set<RankKey,RankCmp>::iterator> iters; // position in set
    vector<string> order; // name order by rank when flushed
    unordered_map<string, int> rank_pos; // 1-based rank by name

    auto build_key = [&](const Student &st){
        RankKey k;
        k.avg = st.avg;
        for(int i=0;i<9;++i) k.scores[i] = st.score[i];
        k.name = st.name;
        return k;
    };

    auto rebuild_ranks = [&](){
        order.clear();
        order.reserve(ranking.size());
        int r=1;
        for (auto it = ranking.begin(); it != ranking.end(); ++it){
            order.push_back(it->name);
        }
        rank_pos.clear();
        for (int i=0;i<(int)order.size(); ++i){
            rank_pos[order[i]] = i+1; // 1-based
        }
    };

    string cmd;
    while (cin >> cmd){
        if (cmd == "ADD"){
            string name; char gender; int cls; int sc[9];
            cin >> name >> gender >> cls;
            for (int i=0;i<9;++i) cin >> sc[i];
            if (started){
                cout << "[Error]Cannot add student now." << '\n';
                continue;
            }
            if (mp.find(name)!=mp.end()){
                cout << "[Error]Add failed." << '\n';
                continue;
            }
            Student st; st.name=name; st.gender=gender; st.cls=cls; for(int i=0;i<9;++i) st.score[i]=sc[i]; st.avg = calc_avg(st.score);
            mp.emplace(name, std::move(st));
        } else if (cmd == "START"){
            // initialize ranking
            if (!started){
                ranking.clear();
                iters.clear();
                for (auto &kv : mp){
                    Student &st = kv.second;
                    st.avg = calc_avg(st.score);
                    auto it = ranking.insert(build_key(st)).first;
                    iters[st.name] = it;
                }
                started = true;
                rebuild_ranks();
            }
        } else if (cmd == "UPDATE"){
            string name; int code, score;
            cin >> name >> code >> score;
            auto it = mp.find(name);
            if (it == mp.end()){
                cout << "[Error]Update failed." << '\n';
                continue;
            }
            Student &st = it->second;
            // if started and already in ranking, erase old key before changing
            if (started){
                auto it2 = iters.find(name);
                if (it2 != iters.end()){
                    ranking.erase(it2->second);
                }
            }
            st.score[code] = score;
            st.avg = calc_avg(st.score);
            if (started){
                auto newit = ranking.insert(build_key(st)).first;
                iters[name] = newit;
            }
        } else if (cmd == "FLUSH"){
            if (started){
                // rebuild order and rank positions from current ranking set
                rebuild_ranks();
            }
        } else if (cmd == "PRINTLIST"){
            if (!started){
                // No spec for printing before start; but START occurs before others as per statement
                // We will print nothing.
            } else {
                // Ensure we have a current rank list; if empty but started, rebuild once
                if (order.empty() && !ranking.empty()) rebuild_ranks();
                int r=1;
                for (const string &name : order){
                    const Student &st = mp[name];
                    cout << r << ' ' << st.name << ' ' << (st.gender=='M'?"male":"female") << ' ' << st.cls << ' ' << st.avg << '\n';
                    ++r;
                }
            }
        } else if (cmd == "QUERY"){
            string name; cin >> name;
            auto it = mp.find(name);
            if (it == mp.end()){
                cout << "[Error]Query failed." << '\n';
                continue;
            }
            if (!started){
                // ranking not started; but spec says START appears before other ops except ADD. We'll treat as not found ranking.
                cout << "[Error]Query failed." << '\n';
                continue;
            }
            // If no flush yet, the rank_pos is based on last FLUSH/START only
            auto rp = rank_pos.find(name);
            if (rp == rank_pos.end()){
                // not found in current rank_pos (e.g., empty due to no students)
                cout << "[Error]Query failed." << '\n';
            } else {
                cout << "STUDENT " << name << " NOW AT RANKING " << rp->second << '\n';
            }
        } else if (cmd == "END"){
            break;
        } else {
            // Unknown command; ignore
        }
    }

    return 0;
}

