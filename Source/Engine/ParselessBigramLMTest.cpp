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

#include <memory>

#include "ParselessBigramLM.h"
#include "gtest/gtest.h"

namespace McBopomofo {

constexpr char kSampleBigramData[] =
    R"(# format org.openvanilla.mcbopomofo.sorted
<BOS> a alpha -0.5
a b alpha beta -0.25
a b alpha-alt beta-alt -0.75
b <EOS> beta -0.125
)";

TEST(ParselessBigramLMTest, UnopenedInstanceReturnsNothing) {
  ParselessBigramLM lm;
  EXPECT_FALSE(lm.isLoaded());
  EXPECT_TRUE(lm.getBigrams("a", "b").empty());
}

TEST(ParselessBigramLMTest, ReturnsSortedSpaceSeparatedResults) {
  auto db = std::make_unique<ParselessPhraseDB>(kSampleBigramData,
                                                sizeof(kSampleBigramData));
  ParselessBigramLM lm;
  ASSERT_TRUE(lm.open(std::move(db)));

  auto results = lm.getBigrams("a", "b");
  ASSERT_EQ(results.size(), 2);
  EXPECT_EQ(results[0].previousValue(), "alpha");
  EXPECT_EQ(results[0].currentValue(), "beta");
  EXPECT_DOUBLE_EQ(results[0].score(), -0.25);
  EXPECT_EQ(results[1].previousValue(), "alpha-alt");
  EXPECT_EQ(results[1].currentValue(), "beta-alt");
}

TEST(ParselessBigramLMTest, ReturnsBeginningOfSentenceResult) {
  auto db = std::make_unique<ParselessPhraseDB>(kSampleBigramData,
                                                sizeof(kSampleBigramData));
  ParselessBigramLM lm;
  ASSERT_TRUE(lm.open(std::move(db)));

  auto results = lm.getBigrams(
      Formosa::Gramambular2::LanguageModel::kBeginningOfSentenceReading, "a");
  ASSERT_EQ(results.size(), 1);
  EXPECT_EQ(results[0].previousValue(), "");
  EXPECT_EQ(results[0].currentValue(), "alpha");
  EXPECT_DOUBLE_EQ(results[0].score(), -0.5);
}

TEST(ParselessBigramLMTest, ReturnsEndOfSentenceResult) {
  auto db = std::make_unique<ParselessPhraseDB>(kSampleBigramData,
                                                sizeof(kSampleBigramData));
  ParselessBigramLM lm;
  ASSERT_TRUE(lm.open(std::move(db)));

  auto results = lm.getBigrams(
      "b", Formosa::Gramambular2::LanguageModel::kEndOfSentenceReading);
  ASSERT_EQ(results.size(), 1);
  EXPECT_EQ(results[0].previousValue(), "beta");
  EXPECT_EQ(results[0].currentValue(), "");
  EXPECT_DOUBLE_EQ(results[0].score(), -0.125);
}

TEST(ParselessBigramLMTest, CloseIsIdempotent) {
  auto db = std::make_unique<ParselessPhraseDB>(kSampleBigramData,
                                                sizeof(kSampleBigramData));
  ParselessBigramLM lm;
  ASSERT_TRUE(lm.open(std::move(db)));
  lm.close();
  lm.close();
  EXPECT_FALSE(lm.isLoaded());
}

}  // namespace McBopomofo
