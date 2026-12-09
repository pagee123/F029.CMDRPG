### 一、 語言核心特性
- 強型別列舉（enum class）
用在 GameState、JobType、SkillEffectType、ItemEffectType 以及各種選單選項（MainMenuChoice、ExploreChoice、BattleChoice 等）。
避免不同列舉之間的名稱衝突，也防止不小心把列舉當成一般整數隱性轉換。

- 結構化繫結（Structured Bindings，C++17）
在 openInventoryMenu 裡用 for (const auto& [id, count] : inventory_) 走訪 std::map，直接解出道具 ID 與數量，比寫 it->first、it->second 清爽許多。

 - Lambda 表達式與區域輔助函式（[&] 捕捉）
在早期或重構過程中用來封裝局部小邏輯，同時搭配檔案內的匿名命名空間（namespace { ... }）放置 waitKey，把檔案內部工具函式藏起來、避免污染全域命名空間。

 - 範圍 for 迴圈與 const auto& 參考
走訪地下城區域、技能清單、戰利品清單時避免不必要的複製，提升效能與可讀性。

 - 型別推導（auto）與明確轉型（static_cast）
搭配迭代器、存檔載入結果與數值倍率計算（如 double 倍率轉 int 傷害或治療量），讓意圖清楚且避免窄化轉換警告。

### 二、 標準函式庫（STL）與現代工具
 - std::optional<T>（C++17）
用在 player_、enemy_ 以及 save::loadGame(...) 的回傳值。
清楚表達「目前沒有玩家／沒有敵人／讀檔失敗」的空狀態，搭配 .has_value()、.reset()、解參考 *player_ 與箭頭運算子 -> 寫起來更安全。

 - 關聯式容器 std::map<std::string, int>
用作背包系統（inventory_），以道具 id 作為鍵值儲存持有數量，方便查詢、累加、扣減與在數量歸零時用 .erase(...) 移除。

 - 動態陣列 std::vector<T>
用來存放地下城區域、怪物模板、職業技能、選單項目與戰利品掉落結果。

 - 現代亂數庫（<random>：std::mt19937、std::random_device、std::uniform_int_distribution）
抽成獨立的 Random 模組後提供統一引擎 rngEngine() 與 chance(percent)，取代傳統 C 語言的 rand() / srand()，機率分佈更均勻也更容易維護。

 - 常用演算法（<algorithm>：std::max、std::min、std::clamp）
用来限制數值上下界，例如閃避率、逃跑率、暴擊率、多段攻擊次數，以及確保傷害或治療量至少為 1。

### 三、 程式架構與工程實踐
 - 介面與實作分離（.hpp / .cpp）：把資料表（ItemData、SkillData、DungeonData）、存檔（SaveSystem）、亂數（Random）、戰利品（LootSystem）、主控狀態機（Game）拆開，修改數值或規則時不會牽一髮動全身。

 - 資料驅動設計（Data-Driven）：技能效果、道具效果與區域配置交由資料結構與列舉描述，Game.cpp 依照欄位動態執行，減少重複的 if / else 分支。

 - 防呆與邊界檢查：包含空指標／空 optional 檢查、空怪物清單（empty()）防呆、索引範圍檢查，以及取消或 MP 不足時「不消耗戰鬥回合」的流程控制。

### 四、 平台相關的基礎功能（Windows 主控台）
 - 使用 <cstdlib> 的 system("cls") 清空主控台畫面，以及 <conio.h> 的 _getch() 搭配 ConsoleUI 處理即時按鍵與選單互動。