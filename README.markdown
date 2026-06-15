# McBopomofo Bigram

本專案嘗試為 McBopomofo 小麥注音加入 Bigram 的支援，單純是筆者實作 Bigram 演算法的個人專案，所以：

- 沒有預先編譯好的版本可供下載
- 無法提出 Issue 或 PR
- 不提供 Bigram 詞頻資料

## Bigram

### 詞頻資料庫

- `McBopomofo/Source/Data/data-bigram.txt` 僅含範例內容，因隱私問題恕無法提供筆者自用版本。
- Bigram 檔案格式等詳細資訊請參閱 [Bigram Language Model](Source/Data/BigramLanguageModel.md)。

### 斷詞與詞頻分析

您可以透過中研院開發的中文斷詞系統，蒐集您平時自己寫過的文章、通訊軟體聊天等內容，進行斷詞與詞頻分析，以產生屬於您自己的 `data-bigram.txt`：

- [CKIP CoreNLP](https://github.com/ckiplab/ckipnlp)
- [CKIP Transformers](https://github.com/ckiplab/ckip-transformers)

## 軟體授權

本專案採用 MIT License 釋出，使用者可自由使用、散播本軟體，惟散播時必須完整保留版權聲明及軟體授權（[詳全文](https://github.com/openvanilla/McBopomofo/blob/master/LICENSE.txt)）。
