#include <iostream>
#include <cassert>
#include <string>
#include <map>

// TimeSeries：一个词在不同年份的出现次数（year -> count）
// 用 std::map 存，会自动按年份排序
class TimeSeries {
public:
    // 记录某年 + 次数（同一年出现多次就累加）
    void put(int year, int count) {
        data[year] += count;
    }

    // 查某年的次数，没有就返回 0
    int get(int year) {
        auto it = data.find(year);
        return it == data.end() ? 0 : it->second;
    }

    // 总次数（所有年份加起来）
    int totalCount() {
        int sum = 0;
        for (const auto& kv : data) {
            sum += kv.second;
        }
        return sum;
    }

private:
    std::map<int, int> data;   // year -> count
};

// NgramMap：词 -> TimeSeries（一个词对应一个时间序列）
class NgramMap {
public:
    // 记录：某词在某年出现了 count 次
    void addCount(const std::string& word, int year, int count) {
        map_[word].put(year, count);
    }

    // 查某词某年的次数
    int count(const std::string& word, int year) {
        auto it = map_.find(word);
        if (it == map_.end()) {
            return 0;
        }
        return it->second.get(year);
    }

    // 查某词的总次数
    int totalCount(const std::string& word) {
        auto it = map_.find(word);
        if (it == map_.end()) {
            return 0;
        }
        return it->second.totalCount();
    }

private:
    std::map<std::string, TimeSeries> map_;   // word -> TimeSeries
};

int main() {
    NgramMap ng;
    ng.addCount("cat", 2000, 5);
    ng.addCount("cat", 2001, 3);
    ng.addCount("cat", 2000, 2);      // 同一年累加 -> 7
    ng.addCount("dog", 2000, 10);

    assert(ng.count("cat", 2000) == 7);
    assert(ng.count("cat", 2001) == 3);
    assert(ng.count("cat", 1999) == 0);    // 没有的年份 -> 0
    assert(ng.count("bird", 2000) == 0);   // 没有的词 -> 0
    assert(ng.totalCount("cat") == 10);    // 7 + 3
    assert(ng.totalCount("dog") == 10);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
