#include <iostream>
#include <queue>
#include <vector>
#include <unordered_set>
#include <string>
#include <algorithm>

using namespace std;

// State struct for the game
struct State {
    int missionariesLeft;
    int cannibalsLeft;
    bool boatOnLeft;  // true = boat on left bank
    int missionariesRight;
    int cannibalsRight;

    State(int ml, int cl, bool boat, int mr, int cr) :
        missionariesLeft(ml), cannibalsLeft(cl), boatOnLeft(boat),
        missionariesRight(mr), cannibalsRight(cr) {}

    bool isValid() const {
        // Check counts not negative or above 3
        if (missionariesLeft < 0 || missionariesRight < 0 ||
            cannibalsLeft < 0 || cannibalsRight < 0)
            return false;

        if (missionariesLeft > 3 || missionariesRight > 3 ||
            cannibalsLeft > 3 || cannibalsRight > 3)
            return false;

        // Missionaries not outnumbered on left bank
        if (missionariesLeft > 0 && missionariesLeft < cannibalsLeft)
            return false;

        // Missionaries not outnumbered on right bank
        if (missionariesRight > 0 && missionariesRight < cannibalsRight)
            return false;

        return true;
    }

    bool isGoal() const {
        return missionariesRight == 3 && cannibalsRight == 3;
    }

    // Serialize state to string for hashing/visited check
    string toString() const {
        return to_string(missionariesLeft) + "," +
               to_string(cannibalsLeft) + "," +
               to_string(boatOnLeft) + "," +
               to_string(missionariesRight) + "," +
               to_string(cannibalsRight);
    }
};

// Possible moves of (missionaries, cannibals) on the boat
const vector<pair<int, int>> moves = {
    {2,0}, {0,2}, {1,1}, {1,0}, {0,1}
};

struct Node {
    State state;
    Node* parent;

    Node(State s, Node* p = nullptr) : state(s), parent(p) {}
};

// BFS function to find the solution path
Node* bfs() {
    State start(3, 3, true, 0, 0);
    queue<Node*> q;
    unordered_set<string> visited;

    Node* root = new Node(start);
    q.push(root);
    visited.insert(start.toString());

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        if (current->state.isGoal()) {
            return current; // Found solution
        }

        // Try all possible moves
        for (auto m : moves) {
            int mMove = m.first;
            int cMove = m.second;

            State next = current->state;

            if (next.boatOnLeft) {
                // Move from left to right
                next.missionariesLeft -= mMove;
                next.cannibalsLeft -= cMove;
                next.missionariesRight += mMove;
                next.cannibalsRight += cMove;
            } else {
                // Move from right to left
                next.missionariesLeft += mMove;
                next.cannibalsLeft += cMove;
                next.missionariesRight -= mMove;
                next.cannibalsRight -= cMove;
            }

            // Move the boat
            next.boatOnLeft = !next.boatOnLeft;

            if (next.isValid()) {
                string key = next.toString();
                if (visited.find(key) == visited.end()) {
                    visited.insert(key);
                    Node* child = new Node(next, current);
                    q.push(child);
                }
            }
        }
    }

    return nullptr; // No solution found
}

// Helper function to print the solution path by backtracking parents
void printSolution(Node* node) {
    vector<State> path;
    while (node != nullptr) {
        path.push_back(node->state);
        node = node->parent;
    }
    reverse(path.begin(), path.end());

    cout << "Solution found in " << path.size()-1 << " moves.\n\n";
    for (size_t i = 0; i < path.size(); i++) {
        cout << "Step " << i << ":\n";
        cout << "Left bank: " << path[i].missionariesLeft << " missionaries, " << path[i].cannibalsLeft << " cannibals.\n";
        cout << "Right bank: " << path[i].missionariesRight << " missionaries, " << path[i].cannibalsRight << " cannibals.\n";
        cout << "Boat on " << (path[i].boatOnLeft ? "left" : "right") << " bank.\n\n";
    }
}

int main() {
    Node* solution = bfs();

    if (solution) {
        printSolution(solution);
    } else {
        cout << "No solution found.\n";
    }

    return 0;
}
