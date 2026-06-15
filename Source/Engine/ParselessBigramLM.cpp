// Copyright (c) 2026 Chiahong Hong.
//
// Permission is hereby granted, free of charge, to any person
// obtaining a copy of this software and associated documentation
// files (the "Software"), to deal in the Software without
// restriction, including without limitation the rights to use,
// copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the
// Software is furnished to do so, subject to the following
// conditions:
//
// The above copyright notice and this permission notice shall be
// included in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
// EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
// OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
// NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
// HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
// WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
// OTHER DEALINGS IN THE SOFTWARE.

#include "ParselessBigramLM.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

namespace McBopomofo {

bool ParselessBigramLM::isLoaded() const { return db_ != nullptr; }

bool ParselessBigramLM::open(const char* path) {
  if (!mmapedFile_.open(path)) {
    return false;
  }
  db_ = std::unique_ptr<ParselessPhraseDB>(new ParselessPhraseDB(
      mmapedFile_.data(), mmapedFile_.length(), /*validate_pragma=*/true));
  return true;
}

bool ParselessBigramLM::open(std::unique_ptr<ParselessPhraseDB> db) {
  if (db_ != nullptr) {
    return false;
  }
  db_ = std::move(db);
  return true;
}

void ParselessBigramLM::close() {
  mmapedFile_.close();
  db_ = nullptr;
}

std::vector<Formosa::Gramambular2::LanguageModel::Bigram>
ParselessBigramLM::getBigrams(const std::string& previousReading,
                              const std::string& currentReading) const {
  if (db_ == nullptr) {
    return {};
  }

  std::vector<Formosa::Gramambular2::LanguageModel::Bigram> results;
  const std::string prefix = previousReading + " " + currentReading + " ";
  const bool isBeginningOfSentence =
      previousReading ==
      Formosa::Gramambular2::LanguageModel::kBeginningOfSentenceReading;
  const bool isEndOfSentence =
      currentReading ==
      Formosa::Gramambular2::LanguageModel::kEndOfSentenceReading;
  for (const auto& row : db_->findRows(prefix)) {
    std::string previousValue;
    std::string currentValue;
    double score = 0;

    auto it = row.begin();
    while (it != row.end() && *it != ' ') {
      ++it;
    }

    if (it != row.end()) {
      ++it;
    }

    while (it != row.end() && *it != ' ') {
      ++it;
    }

    if (it != row.end()) {
      ++it;
    }

    if (isBeginningOfSentence) {
      const auto* currentValueBegin = it;
      while (it != row.end() && *it != ' ') {
        ++it;
      }
      currentValue = std::string(currentValueBegin, it);
    } else {
      const auto* previousValueBegin = it;
      while (it != row.end() && *it != ' ') {
        ++it;
      }
      previousValue = std::string(previousValueBegin, it);
    }

    if (it != row.end()) {
      ++it;
    }

    if (!isBeginningOfSentence && !isEndOfSentence) {
      const auto* currentValueBegin = it;
      while (it != row.end() && *it != ' ') {
        ++it;
      }
      currentValue = std::string(currentValueBegin, it);

      if (it != row.end()) {
        ++it;
      }
    }

    if (it != row.end()) {
      score = std::stod(std::string(it, row.end()));
    }

    results.emplace_back(std::move(previousValue), std::move(currentValue),
                         score);
  }

  std::stable_sort(results.begin(), results.end(),
                   [](const auto& lhs, const auto& rhs) {
                     return lhs.score() > rhs.score();
                   });
  return results;
}

}  // namespace McBopomofo
