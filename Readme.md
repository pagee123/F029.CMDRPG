# 迷霧地牢 RPG (Mist Dungeon RPG)

一個使用 C++17 撰寫的 Windows 主控台回合制文字冒險遊戲，支援方向鍵選單操作、多職業選擇、角色屬性成長與純文字存讀檔功能。

## 功能特色

- **主控台方向鍵選單**：支援 `↑` / `↓` 方向鍵與 `W` / `S` 切換選項，`Enter` 確認。
- **多種初始職業**：提供戰士（Warrior）、法師（Mage）、盜賊（Rogue），各自擁有不同的初始屬性與成長曲線。
- **角色狀態系統**：包含等級（LV）、經驗值（EXP）、HP / MP、物攻 / 魔攻、物防 / 魔防、敏捷（AGI）與幸運（LUK）。
- **純文字存讀檔**：可將目前角色狀態儲存至 `save.txt`，下次啟動時讀取進度繼續冒險。

## 專案結構

```text
MistDungeonRPG/
├── main.cpp          # 程式進入點與終端機 UTF-8 編碼設定
├── InputKeys.hpp     # 方向鍵與控制鍵按鍵碼常數
├── GameTypes.hpp     # 遊戲狀態、職業與選單選項列舉
├── ConsoleUI.hpp     # 泛用主控台選單渲染與按鍵讀取模板
├── Character.hpp     # 角色類別宣告
├── Character.cpp     # 角色建構與傷害計算實作
├── JobStats.hpp      # 職業數值結構與查詢宣告
├── JobStats.cpp      # 各職業初始數值與升級成長設定
├── SaveSystem.hpp    # 存檔與讀檔介面宣告
├── SaveSystem.cpp    # 純文字（鍵=值）存讀檔實作
├── Game.hpp          # 遊戲主狀態機宣告
├── Game.cpp          # 主選單、建角、探索與戰鬥流程實作
└── README.md         # 專案說明文件
```

## 環境需求與編譯方式

- **作業系統**：Windows（使用 `<conio.h>` 與 `<windows.h>` 處理終端機按鍵與 UTF-8 輸出）
- **編譯器**：支援 C++17 的 `g++`（MSYS2 / MinGW）或 MSVC

### 使用 g++ 編譯

在專案原始碼資料夾開啟終端機，執行以下指令編譯所有 `.cpp` 檔案：

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp Game.cpp Character.cpp JobStats.cpp SaveSystem.cpp -o dungeon.exe
```

編譯完成後執行：

```powershell
.\dungeon.exe
```

## 操作說明

| 按鍵 | 功能 |
| :--- | :--- |
| `↑` / `W` | 向上移動選單游標 |
| `↓` / `S` | 向下移動選單游標 |
| `Enter` | 確認目前選項 |

## 待辦與擴充規劃

### 已完成
- [x] 主選單與方向鍵互動介面（`ConsoleUI`）
- [x] 多職業選擇（戰士、法師、盜賊）與自訂角色名稱
- [x] 角色完整屬性查詢與 `save.txt` 純文字存讀檔（`SaveSystem`）

### 近期開發目標
- [ ] **探索隨機事件**：在「向前探索」時觸發遇敵、發現寶箱、恢復泉水或無異常等事件
- [ ] **怪物與回合制戰鬥（`handleBattle`）**：實作攻擊、防禦、逃跑與依據敏捷（`AGI`）決定先後手的戰鬥流程
- [ ] **經驗值與升級系統**：擊敗怪物後獲得 `EXP`，升級時套用各職業的成長曲線（`getJobGrowthStats`）並回滿狀態
- [ ] **遊戲結束流程（`handleGameOver`）**：角色 `HP` 歸零時顯示戰績結算，並提供返回主選單或讀取存檔選項

### 進階擴充構想
- [ ] **職業專屬技能系統**：消耗 `MP` 施放主動技能，區分物理傷害（`ATK` vs `DEF`）與魔法傷害（`MATK` vs `MDEF`）
- [ ] **暴擊與閃避機制**：讓幸運（`LUK`）與敏捷（`AGI`）實際影響暴擊率與閃避率
- [ ] **背包與道具系統**：加入生命藥水、魔力藥水與基礎裝備欄位，並同步擴充存讀檔格式
- [ ] **地牢層數與 Boss 戰**：設計探索深度計數器，每前進一定步數遭遇層主 Boss