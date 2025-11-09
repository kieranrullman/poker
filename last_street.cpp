#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

enum Suit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum Rank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };
enum Value {
    HIGH_CARD,
    ONE_PAIR,
    TWO_PAIR,
    THREE_OF_A_KIND,
    STRAIGHT,
    FLUSH,
    FULL_HOUSE,
    FOUR_OF_A_KIND,
    STRAIGHT_FLUSH,
    ROYAL_FLUSH
};

class Card {
    public:
        Suit suit;
        Rank rank;
        Card() = default;
        Card(Suit s, Rank r) : suit(s), rank(r) {}
};

class Hand {
    public:
        Card shown_cards[4];
        Card hidden_card;
        Value value;
        std::vector<int> ranks;
        std::map<int, int> freq;
        std::set<int> suits;
        Hand(Card sc[4], Card hc) : hidden_card(hc) {
            for (int i = 0; i < 4; i++) {
                shown_cards[i] = sc[i];
            }
            for (auto &c : shown_cards) {
                ranks.push_back(c.rank + 2);
                freq[c.rank + 2]++;
                suits.insert(c.suit);
            }
            ranks.push_back(hidden_card.rank + 2);
            freq[hidden_card.rank + 2]++;
            suits.insert(hidden_card.suit);
            sort(ranks.begin(), ranks.end());
            bool straight = true;
            bool flush = (suits.size() == 1);
            if (ranks != std::vector<int>{2,3,4,5,14}) {
                for (int i = 1; i < 5; i++) {
                    if (ranks[i] != ranks[i-1] + 1) straight = false;
                }
            }
            bool straightFlush = straight && flush;
            if (straightFlush && ranks[0] == 10) {
                value = ROYAL_FLUSH;
            } else if (straightFlush) {
                value = STRAIGHT_FLUSH;
            } else if (flush) {
                value = FLUSH;
            } else if (straight) {
                value = STRAIGHT;
            } else {
                if (freq.size() == 2) {
                    for (auto &p : freq) {
                        if (p.second == 3 || p.second == 2) {
                            value = FULL_HOUSE;
                        }                       
                    }
                }
                else if (freq.size() == 3) {
                    bool three_found = false;
                    for (auto &p : freq) {
                        if (p.second == 3) three_found = true;
                    }
                    if (three_found) {
                        value = THREE_OF_A_KIND;
                    } else {
                        value = TWO_PAIR;
                    }
                } else if (freq.size() == 4) {
                    value = ONE_PAIR;
                } else {
                    value = HIGH_CARD;
                }
            }
        }
        int compare(Hand& other) {
            if (value != other.value) return value - other.value;
            else {
                if (value == ROYAL_FLUSH) return 0;
                else if (value == STRAIGHT_FLUSH || value == STRAIGHT) {
                    if (ranks == std::vector<int>{2,3,4,5,14}) {
                        if (other.ranks == std::vector<int>{2,3,4,5,14}) return 0;
                        else return -1;
                    }
                    else if (other.ranks == std::vector<int>{2,3,4,5,14}) return 1;
                    else {
                        int index = 4;
                        while (ranks[index] == other.ranks[index]) index--;
                        return ranks[index] - other.ranks[index];
                    }
                } else if (value == FULL_HOUSE) {
                    int three1 = 0, three2 = 0;
                    int two1 = 0, two2 = 0;
                    for (auto &p : freq) {
                        if (p.second == 3) three1 = p.first;
                        else two1 = p.first;
                    }
                    for (auto &p : other.freq) {
                        if (p.second == 3) three2 = p.first;
                        else two2 = p.first;
                    }
                    if (three1 != three2) return three1 - three2;
                    else return two1 - two2;
                } else if (value == THREE_OF_A_KIND) {
                    int three1 = 0, three2 = 0;
                    std::vector<int> kickers1, kickers2;
                    for (auto &p : freq) {
                        if (p.second == 3) three1 = p.first;
                        else kickers1.push_back(p.first);
                    }
                    for (auto &p : other.freq) {
                        if (p.second == 3) three2 = p.first;
                        else kickers2.push_back(p.first);
                    }
                    if (three1 != three2) return three1 - three2;
                    sort(kickers1.rbegin(), kickers1.rend());
                    sort(kickers2.rbegin(), kickers2.rend());
                    for (size_t i = 0; i < kickers1.size(); i++) {
                        if (kickers1[i] != kickers2[i]) return kickers1[i] - kickers2[i];
                    }
                    return 0;
                } else if (value == TWO_PAIR) {
                    std::vector<int> pairs1, pairs2;
                    int kicker1 = 0, kicker2 = 0;
                    for (auto &p : freq) {
                        if (p.second == 2) pairs1.push_back(p.first);
                        else kicker1 = p.first;
                    }
                    for (auto &p : other.freq) {
                        if (p.second == 2) pairs2.push_back(p.first);
                        else kicker2 = p.first;
                    }
                    sort(pairs1.rbegin(), pairs1.rend());
                    sort(pairs2.rbegin(), pairs2.rend());
                    for (size_t i = 0; i < pairs1.size(); i++) {
                        if (pairs1[i] != pairs2[i]) return pairs1[i] - pairs2[i];
                    }
                    return kicker1 - kicker2;
                } else if (value == ONE_PAIR) {
                    int pair1 = 0, pair2 = 0;
                    std::vector<int> kickers1, kickers2;
                    for (auto &p : freq) {
                        if (p.second == 2) pair1 = p.first;
                        else kickers1.push_back(p.first);
                    }
                    for (auto &p : other.freq) {
                        if (p.second == 2) pair2 = p.first;
                        else kickers2.push_back(p.first);
                    }
                    if (pair1 != pair2) return pair1 - pair2;
                    sort(kickers1.rbegin(), kickers1.rend());
                    sort(kickers2.rbegin(), kickers2.rend());
                    for (size_t i = 0; i < kickers1.size(); i++) {
                        if (kickers1[i] != kickers2[i]) return kickers1[i] - kickers2[i];
                    }
                    return 0;
                } else {
                    for (int i = 4; i >= 0; i--) {
                        if (ranks[i] != other.ranks[i]) return ranks[i] - other.ranks[i];
                    }
                    return 0;
                }
            }
        }
};

int main() {
    std::vector<Card*> deck;
    for (int i = 0; i < 4; i++) {
        for(int j = 0; j < 13; j++) {
            deck.push_back(new Card(static_cast<Suit>(i), static_cast<Rank>(j)));
        }
    }
    Hand* h1;
    Hand* h2;
    int total_hands = (52-8)*(52-9);
    int h1_wins = 0, h2_wins = 0;
    Card h1shown[4];
    Card h2shown[4];
    for (int i = 0; i < 4; i++) {
        h1shown[i] = *deck[0];
        deck.erase(deck.begin());
        h2shown[i] = *deck[0];
        deck.erase(deck.begin());
    }
    for (auto c1 : deck) {
        for (auto c2 : deck) {
            if (c1 == c2) continue;
            h1 = new Hand(h1shown, *c1);
            h2 = new Hand(h2shown, *c2);
            int result = h1->compare(*h2);
            if (result > 0) {
                h1_wins++;
            } else if (result < 0) {
                h2_wins++;
            }
            delete h1;
            delete h2;
        }
    }
    std::cout << "Hand 1 wins " << (double) h1_wins / total_hands << std::endl;
    std::cout << "Hand 2 wins " << (double) h1_wins / total_hands << std::endl;
    return 0;
}