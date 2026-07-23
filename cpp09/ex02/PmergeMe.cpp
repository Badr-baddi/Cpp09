#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe& other) : _vec(other._vec), _deq(other._deq) {}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
    if (this != &other) {
        this->_vec = other._vec;
        this->_deq = other._deq;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

bool PmergeMe::parseInput(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        std::istringstream iss(arg);
        std::string token;

        while (iss >> token) {
            char* endPtr;
            long val = std::strtol(token.c_str(), &endPtr, 10);
            if (*endPtr != '\0' || val <= 0 || val > 2147483647) {
                return false;
            }
            _vec.push_back(static_cast<int>(val));
            _deq.push_back(static_cast<int>(val));
        }
    }
    return !_vec.empty();
}

std::vector<size_t> PmergeMe::generateJacobsthalSequence(size_t n) const {
    std::vector<size_t> jacob;
    if (n == 0) return jacob;

    size_t j0 = 0, j1 = 1;
    while (j1 < n) {
        size_t next = j1 + 2 * j0;
        jacob.push_back(next);
        j0 = j1;
        j1 = next;
    }
    return jacob;
}

void PmergeMe::sortVector(std::vector<int>& arr) {
    size_t n = arr.size();
    if (n <= 1) return;

    std::vector<std::pair<int, int> > pairs;
    int straggler = -1;
    bool hasStraggler = (n % 2 != 0);

    for (size_t i = 0; i < n - (hasStraggler ? 1 : 0); i += 2) {
        if (arr[i] > arr[i + 1])
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        else
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
    }

    if (hasStraggler)
        straggler = arr[n - 1];

    std::vector<int> mainChain;
    for (size_t i = 0; i < pairs.size(); ++i) {
        mainChain.push_back(pairs[i].first);
    }

    sortVector(mainChain);

    std::vector<int> pend;
    for (size_t i = 0; i < mainChain.size(); ++i) {
        for (size_t j = 0; j < pairs.size(); ++j) {
            if (pairs[j].first == mainChain[i]) {
                pend.push_back(pairs[j].second);
                break;
            }
        }
    }

    if (!pend.empty()) {
        mainChain.insert(mainChain.begin(), pend[0]);
    }

    std::vector<size_t> jacobSeq = generateJacobsthalSequence(pend.size());
    std::vector<bool> inserted(pend.size(), false);
    if (!pend.empty()) inserted[0] = true;

    for (size_t k = 0; k < jacobSeq.size(); ++k) {
        size_t idx = jacobSeq[k];
        if (idx >= pend.size()) idx = pend.size() - 1;

        for (size_t i = idx; i > 0; --i) {
            if (inserted[i]) break;

            int valToInsert = pend[i];
            std::vector<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), valToInsert);
            mainChain.insert(pos, valToInsert);
            inserted[i] = true;
        }
    }

    for (size_t i = 1; i < pend.size(); ++i) {
        if (!inserted[i]) {
            int valToInsert = pend[i];
            std::vector<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), valToInsert);
            mainChain.insert(pos, valToInsert);
            inserted[i] = true;
        }
    }

    if (hasStraggler) {
        std::vector<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
        mainChain.insert(pos, straggler);
    }

    arr = mainChain;
}

void PmergeMe::sortDeque(std::deque<int>& arr) {
    size_t n = arr.size();
    if (n <= 1) return;

    std::deque<std::pair<int, int> > pairs;
    int straggler = -1;
    bool hasStraggler = (n % 2 != 0);

    for (size_t i = 0; i < n - (hasStraggler ? 1 : 0); i += 2) {
        if (arr[i] > arr[i + 1])
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        else
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
    }

    if (hasStraggler)
        straggler = arr[n - 1];

    std::deque<int> mainChain;
    for (size_t i = 0; i < pairs.size(); ++i) {
        mainChain.push_back(pairs[i].first);
    }

    sortDeque(mainChain);

    std::deque<int> pend;
    for (size_t i = 0; i < mainChain.size(); ++i) {
        for (size_t j = 0; j < pairs.size(); ++j) {
            if (pairs[j].first == mainChain[i]) {
                pend.push_back(pairs[j].second);
                break;
            }
        }
    }

    if (!pend.empty()) {
        mainChain.push_front(pend[0]);
    }

    std::vector<size_t> jacobSeq = generateJacobsthalSequence(pend.size());
    std::vector<bool> inserted(pend.size(), false);
    if (!pend.empty()) inserted[0] = true;

    for (size_t k = 0; k < jacobSeq.size(); ++k) {
        size_t idx = jacobSeq[k];
        if (idx >= pend.size()) idx = pend.size() - 1;

        for (size_t i = idx; i > 0; --i) {
            if (inserted[i]) break;

            int valToInsert = pend[i];
            std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), valToInsert);
            mainChain.insert(pos, valToInsert);
            inserted[i] = true;
        }
    }

    for (size_t i = 1; i < pend.size(); ++i) {
        if (!inserted[i]) {
            int valToInsert = pend[i];
            std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), valToInsert);
            mainChain.insert(pos, valToInsert);
            inserted[i] = true;
        }
    }

    if (hasStraggler) {
        std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), straggler);
        mainChain.insert(pos, straggler);
    }

    arr = mainChain;
}

void PmergeMe::execute() {
    std::cout << "Before: ";
    for (size_t i = 0; i < _vec.size(); ++i) {
        std::cout << _vec[i] << (i + 1 == _vec.size() ? "" : " ");
    }
    std::cout << std::endl;

    std::vector<int> vecCopy = _vec;
    clock_t startVec = clock();
    sortVector(vecCopy);
    clock_t endVec = clock();
    double timeVec = static_cast<double>(endVec - startVec) / CLOCKS_PER_SEC * 1000000.0;

    std::deque<int> deqCopy = _deq;
    clock_t startDeq = clock();
    sortDeque(deqCopy);
    clock_t endDeq = clock();
    double timeDeq = static_cast<double>(endDeq - startDeq) / CLOCKS_PER_SEC * 1000000.0;

    std::cout << "After:  ";
    for (size_t i = 0; i < vecCopy.size(); ++i) {
        std::cout << vecCopy[i] << (i + 1 == vecCopy.size() ? "" : " ");
    }
    std::cout << std::endl;

    std::cout << "Time to process a range of " << _vec.size()
              << " elements with std::vector : " << timeVec << " us" << std::endl;
    std::cout << "Time to process a range of " << _deq.size()
              << " elements with std::deque  : " << timeDeq << " us" << std::endl;
}