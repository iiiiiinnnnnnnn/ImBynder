# ImBynder — JSON Serialization Branch

![C++](https://img.shields.io/badge/C%2B%2B-17%20or%20later-blue)
![Dear ImGui](https://img.shields.io/badge/Dear%20ImGui-Extension-orange)
![JSON](https://img.shields.io/badge/JSON-nlohmann%2Fjson-blue)
![License](https://img.shields.io/badge/License-MIT-green)

**An automatic runtime variable inspector and JSON parameter persistence system for Dear ImGui.**

ImBynderは、`std::unique_ptr` のように直感的に使えるポインター風の変数管理システムを目指したDear ImGuiの拡張ライブラリです。

このブランチでは、通常のランタイムInspector機能にJSONによるパラメータの永続化を追加しています。`ImGui::bynder_ptr<T>` と `ImGui::make_bynder()` による変数宣言を、UI登録とパラメータ保存の共通の定義元として利用できます。

ゲーム開発における移動速度、座標、回転、色などを実行中に調整し、その結果を次回起動時にも利用できます。変数ごとにImGuiの描画処理やJSONの読み書きを記述する必要はありません。

JSON保存を必要としない場合は、[通常版（master）](https://github.com/iiiiiinnnnnnnn/ImBynder/tree/master) を使用してください。

## Screenshots

### コードの記述例（Visual Studio）

![Visual StudioでのImBynderの使用例](Docs/vs.png)

### 実行中の編集画面（Dear ImGui）

![ImBynderの階層型パラメータ編集画面](Docs/demo.png)

## Features

- `bynder_ptr<T>` と `make_bynder()` による変数の自動登録
- オブジェクトの破棄に合わせた自動登録解除（RAII）
- 型に応じたImGuiウィジェットの自動選択とリアルタイム編集
- `/` 区切りのパスによるUIとJSONの階層管理
- 登録パスの先頭要素によるJSONファイルの自動分割
- 変数生成時のJSON読み込みと不足項目の初期値保存
- ImGuiによる値の変更検知とJSONの自動保存
- ファイル単位のJSONキャッシュ
- `DEFINE_JSON_SERIALIZATION()` による独自構造体の保存・読み込み関数の自動生成（1～20メンバ）

## Quick Start

```cpp
#include "ImBynder.h"

class Player
{
private:
    ImGui::bynder_ptr<float> speed =
        ImGui::make_bynder(this, "Player/Movement/Speed", 5.0f);

    ImGui::bynder_ptr<float> jumpPower =
        ImGui::make_bynder(this, "Player/Movement/JumpPower", 10.0f);

    ImGui::bynder_ptr<int> hp =
        ImGui::make_bynder(this, "Player/Status/HP", 100);

    ImGui::bynder_ptr<std::string> name =
        ImGui::make_bynder(this, "Player/Profile/Name", "Player1");
};
```

ImGuiのフレーム内で管理ウィンドウを毎フレーム描画します。

```cpp
ImBynder::Manager::Draw();
```

個別の変数に対する描画処理やJSONファイル操作は不要です。Dear ImGui本体の初期化、フレーム開始・終了、レンダリング処理は通常どおり必要です。

初回起動時には、登録された変数から次のファイルが生成されます。

### Jsons/Player.json

```json
{
    "Movement": {
        "Speed": 5.0,
        "JumpPower": 10.0
    },
    "Profile": {
        "Name": "Player1"
    },
    "Status": {
        "HP": 100
    }
}
```

ImGui上で `Speed` を `8.0` に変更すると、JSONの該当項目も更新されます。次回 `Player` を生成した際には、ソースコードの初期値 `5.0f` ではなく、保存済みの `8.0` が読み込まれます。

## JSON File Structure

JSONファイルは、プログラムのカレントワーキングディレクトリを基準に `Jsons/` 内へ生成されます。フォルダが存在しない場合は自動生成されます。

登録パスの最初の要素をファイル名、残りの要素をJSON内部の階層として扱います。

| 登録パス | 保存先 | JSON内部のパス |
| --- | --- | --- |
| `Player/Movement/Speed` | `Jsons/Player.json` | `Movement/Speed` |
| `Player/Profile/Name` | `Jsons/Player.json` | `Profile/Name` |
| `Enemy/Attack/Power` | `Jsons/Enemy.json` | `Attack/Power` |
| `Camera/Fov` | `Jsons/Camera.json` | `Fov` |
| `Speed` | `Jsons/Default.json` | `Speed` |

```text
Jsons/
├── Player.json
├── Enemy.json
└── Camera.json
```

先頭カテゴリはファイル名に使用されるため、JSON内部には重複して記録されません。パスやファイル名には有効な名前を指定し、同じキーを値とカテゴリの両方に使用しないでください。

## Loading and Saving

### 自動読み込み・初期値の保存

`bynder_ptr` の生成時に `ImBynder::Manager::Register()` が呼ばれ、保存先のJSONを参照します。

- ファイルが存在しない場合は新規生成します。
- 登録パスに値が存在する場合は、その値を変数に読み込みます。
- 登録パスに値が存在しない場合は、指定された初期値を保存します。

例えば次の変数を追加すると、既存の `Player.json` に `Gravity` が存在しない場合、その項目が追加されます。

```cpp
ImGui::bynder_ptr<float> gravity =
    ImGui::make_bynder(this, "Player/Movement/Gravity", 9.8f);
```

既存の保存値は維持されます。コード上の初期値を変更しても、対応する保存値が存在する限り、保存値が優先されます。

### 変更時の自動保存

`ImBynder::Draw::Draw()` は値の変更有無を `bool` で返します。Managerはこの戻り値を用いて、変更された登録項目を特定し、型に対応した保存関数を呼び出します。

| タイミング | 動作 |
| --- | --- |
| `bynder_ptr` の生成 | JSONから復元、または初期値を保存 |
| ImGuiで値を編集 | 対応するJSON項目を更新してファイルへ書き込み |
| ImGuiで値を変更していないフレーム | 保存しない |
| ゲームロジックからの代入 | 代入のみでは保存を実行しない |
| `bynder_ptr` の破棄 | UI登録を解除。JSONの保存値は維持 |

JSONはファイル単位でメモリに保持されるため、変数の登録ごとに同じファイルを読み直す必要はありません。現行の方式では、値が変化したフレームごとに対象ファイルを書き出します。

複合型は登録項目全体を保存するため、構造体の一部をImGuiで編集すると、他のメンバの現在値も一緒に保存されます。

## GUIの編集可否

editable は既定で true です。GUIから編集させない場合だけ、
make_bynder() の第4引数に false を指定します。

~~~cpp
ImGui::bynder_ptr<float> speed =
    ImGui::make_bynder(this, "Player/Speed", 5.0f);

ImGui::bynder_ptr<int> health =
    ImGui::make_bynder(this, "Player/Health", 100, false);

ImGui::bynder_ptr<std::string> name =
    ImGui::make_bynder(this, "Player/Name", "Player1", false);

speed.editable = isDebugMode;

// GUIで編集できなくても、コードからの読み書きは可能
health = 80;
int currentHealth = health.get();
~~~

描画のたびに editable を参照するため、変更後の再登録は不要です。
文字列・ワイド文字列でも同じ指定を利用できます。

編集不可の項目は値を表示したままウィジェットを無効化し、
そのフレームのGUI編集によるJSON保存も行いません。
独自描画もImGuiの無効状態を尊重してください。
独自描画内で直接値を代入する処理までは制限しません。

editable 自体はJSONに保存しません。編集不可でも、生成時のJSON読み込みと
不足項目の初期値保存は従来どおり行います。
コードから値を代入しただけではJSONへ保存されません。

登録先には値と editable のアドレスが保持されるため、
bynder_ptr のコピー・ムーブは禁止しています。
make_bynder() の戻り値からの初期化はC++17のコピー省略で利用できます。

Playerサンプルでは、isAlive の編集可否を約1秒ごとに切り替えます。
登録パスは Player/isAlive(editability toggles every second) です。旧キー Player/isAlive の保存値は自動移行されず、新しいキーに初期値が作成されます。

## API Reference

### `ImGui::bynder_ptr<T>` / `ImGui::make_bynder(owner, name, value)`

値を所有するポインター風のテンプレートクラスと、その生成関数です。生成時にInspectorとJSON管理へ接続します。

| 引数 | 説明 |
| --- | --- |
| `owner` | 所有者のアドレス。メンバ変数の場合は `this` |
| `name` | UIの階層とJSONの保存先を決定する登録パス |
| `value` | 保存値が存在しない場合に使用する初期値 |

### `ImBynder::Manager::Draw()`

登録済みの変数を階層表示し、編集された項目をJSONへ保存します。Dear ImGuiのフレーム内で毎フレーム一度呼び出してください。

### `ImBynder::Draw::Draw(name, value)`

型に応じた編集ウィジェットを描画し、値が変更された場合に `true` を返します。この関数単体では変数を登録したり、JSONへ保存したりしません。

### `DEFINE_JSON_SERIALIZATION(Type, ...)`

独自構造体・クラスの内部で、JSONへ保存するメンバを指定するマクロです。

- 1～20個のメンバ変数に対応します。
- メンバ変数名をJSONのキーとして使用します。
- `to_json()` と `from_json()` を自動生成します。
- C++17で使用できます。MSVCでは `/Zc:preprocessor` が必要です。
- JSON変換とImGuiのカスタム描画は別の機能です。

## Custom Structures

独自構造体は、JSON変換マクロとカスタム描画の特殊化を用いて登録できます。

```cpp
#include "ImBynder.h"
#include <SimpleMath.h>

using namespace DirectX::SimpleMath;

struct Transform
{
    Vector3 position = Vector3::Zero;
    Quaternion rotation = Quaternion::Identity;
    Vector3 scale = Vector3::One;

    DEFINE_JSON_SERIALIZATION(Transform, position, rotation, scale)
};

template<>
struct ImBynder::Draw::Custom<Transform>
{
    static bool Draw(const char* name, Transform& value)
    {
        bool changed = false;

        if (ImGui::TreeNode(name))
        {
            changed |= ImBynder::Draw::Draw("position", value.position);
            changed |= ImBynder::Draw::Draw("rotation", value.rotation);
            changed |= ImBynder::Draw::Draw("scale", value.scale);

            ImGui::TreePop();
        }

        return changed;
    }
};

class GameObject
{
private:
    ImGui::bynder_ptr<Transform> transform =
        ImGui::make_bynder(this, "GameObject/Transform", Transform{});
};
```

カスタム描画は対象型の登録・テンプレートのインスタンス化より前に定義してください。`changed |=` を使用することで、各メンバの描画を省略せず、変更有無を集約できます。JSON変換マクロの引数には、保存したいメンバ名を列挙します。保存用と読み込み用に同じメンバを二度記述する必要はありません。

### Jsons/GameObject.json

```json
{
    "Transform": {
        "position": {
            "x": 0.0,
            "y": 0.0,
            "z": 0.0
        },
        "rotation": {
            "x": 0.0,
            "y": 0.0,
            "z": 0.0,
            "w": 1.0
        },
        "scale": {
            "x": 1.0,
            "y": 1.0,
            "z": 1.0
        }
    }
}
```

## Supported Types

ImGuiによる編集対応とJSON変換対応は別です。JSON対応版では、登録する型に対して読み込み・保存の両方が可能である必要があります。

| 型 | ImGui編集 | JSON変換 |
| --- | --- | --- |
| `bool`、整数型、浮動小数点型 | 対応 | 対応 |
| `std::string`、`std::wstring` | 対応 | 対応（wstringはUTF-8へ変換） |
| `Vector2`、`Vector3`、`Vector4` | 対応 | x/y/z/wの各成分を保存 |
| `Color`、`Quaternion`、`Plane` | 対応 | XMFLOAT4系の成分を保存 |
| `XMFLOAT2`、`XMFLOAT3`、`XMFLOAT4` | 対応 | 成分を保存 |
| `ImVec2`、`ImVec4` | 対応 | 成分を保存 |
| `enum`、`enum class` | 選択肢の定義による | nlohmann/jsonの変換規則に従う |
| `std::vector`、`std::array` | 既存要素の編集 | 要素型がnlohmann/jsonで変換可能な場合 |
| 独自構造体・クラス | `Custom<T>` の特殊化 | `DEFINE_JSON_SERIALIZATION()` または独自の変換関数 |
| Matrix、Rectangle、Ray、Viewport、当たり判定型、`std::optional` など | 型に応じた既存の描画処理 | 別途JSON変換の実装・確認が必要 |

独自型を含むコンテナでは、各要素のJSON変換方法にも注意してください。直接登録できる型であっても、コンテナ内部で同じ変換が自動的に適用されるとは限りません。

## Installation

1. JSON対応ブランチをダウンロード、またはクローンします。
2. ImBynderのヘッダーと、同梱されているDear ImGuiのソースをプロジェクトに追加します。
3. ImBynderおよびDear ImGuiのインクルードパスを設定し、ImGui本体の `.cpp` と使用するバックエンドの `.cpp` をコンパイル対象に追加します。
4. `misc/cpp/imgui_stdlib.cpp` をコンパイル対象に追加します。
5. DirectXTKの `SimpleMath.h` とDirectXMathの `DirectXCollision.h` が参照できるようにします。
6. [nlohmann/json](https://github.com/nlohmann/json) を導入し、`#include <nlohmann/json.hpp>` が使用できるようにします。
7. C++17以降を有効にし、MSVCでは標準準拠のプリプロセッサを有効にします。
8. `ImBynder.h` をインクルードし、ImGuiのフレーム内で `ImBynder::Manager::Draw()` を呼び出します。

nlohmann/jsonはヘッダーのみで利用できるライブラリです。例えば公式の単一ヘッダー版を使用する場合は、インクルードディレクトリの下に `nlohmann/json.hpp` が存在する構成にしてください。既に導入済みの場合は重複して追加する必要はありません。

Dear ImGuiの既存版と同梱版を二重にコンパイルしないようにしてください。ImGui本体の初期化については [Getting Started](https://github.com/ocornut/imgui/wiki/Getting-Started) を参照してください。

## Visual Studio / MSVC Configuration

### C++言語規格

プロジェクトのプロパティを開き、C/C++ → 言語 → C++言語標準をC++17以降に設定します。

```text
/std:c++17
```

### 標準準拠のプリプロセッサ（必須）

`DEFINE_JSON_SERIALIZATION()` は可変長引数マクロの `__VA_ARGS__` を別のマクロへ転送し、各メンバに個別の処理を適用します。従来型MSVCプリプロセッサでは、転送された引数が正しく分割されないことがあるため、標準準拠のプリプロセッサを使用してください。

Visual Studioでプロジェクトを右クリックし、プロパティを開きます。構成を「すべての構成」、プラットフォームを「すべてのプラットフォーム」にしたうえで、次の設定を有効にします。

```text
構成プロパティ
  C/C++
    プリプロセッサ
      標準準拠のプリプロセッサを使用する
        はい (/Zc:preprocessor)
```

設定項目が見つからない場合は、C/C++ → コマンドライン → 追加のオプションへ以下を追加してください。

```text
/Zc:preprocessor
```

Visual Studio 2019 バージョン16.5以降のMSVCで使用できるオプションです。C++20への変更は必要ありません。

#### マクロ展開エラーの例

次の記述がコンパイルできない場合は、プリプロセッサ設定を確認してください。

```cpp
DEFINE_JSON_SERIALIZATION(Transform, position, rotation, scale)
```

従来型プリプロセッサでは、以下のように複数のメンバが一つの引数として展開される場合があります。

```cpp
ImBynder::JsonManager::Field(
    imbynderData, "position, rotation, scale",
    imbynderObject.position, rotation, scale);
```

正常な展開では `position`、`rotation`、`scale` ごとに `Field()` が呼ばれます。`/Zc:preprocessor` を有効にし、プロジェクトをリビルドしてください。

MSVCのプリプロセッサモードは `_MSVC_TRADITIONAL` で確認できます。値が `1` なら従来型、`0` なら標準準拠モードです。

参考資料：[Microsoft Learn — /Zc:preprocessor](https://learn.microsoft.com/ja-jp/cpp/build/reference/zc-preprocessor?view=msvc-170) / [新しいMSVCプリプロセッサの概要](https://learn.microsoft.com/ja-jp/cpp/preprocessor/preprocessor-experimental-overview?view=msvc-170)

## Requirements

- C++17以降（`std::filesystem` を使用）
- Dear ImGui（同梱）
- nlohmann/json
- Windows / DirectXTK / DirectXMath
- MSVCを使用する場合は標準準拠プリプロセッサ（`/Zc:preprocessor`）

## Notes / Limitations

- `imgui.ini` は主にImGui自体のUI状態を保存するためのファイルです。`Jsons/` はゲーム側のパラメータを保存するためのもので、役割が異なります。
- 同じ登録パスを使用する複数インスタンスは、同一のJSON項目を共有します。既に生成済みの別インスタンスに編集結果が自動同期されるわけではありません。個体別に保存したい場合は、安定した個体IDなどを登録パスに含めてください。
- 登録名の変更は保存先の変更を意味します。古いキーの自動移行・削除は行われません。
- 登録パス単位の初期値補完と、独自構造体の内部メンバ単位の補完は異なります。既存JSONにメンバを追加する場合は、読み込み処理に合わせてJSONの移行を行ってください。
- ファイルがメモリに保持されるため、実行中の外部JSON編集を自動検出する機能とは異なります。
- ドラッグ操作では変更フレームごとにファイルが書き出されます。大量のパラメータを頻繁に編集する場合は書き込み頻度に注意してください。
- 保存先には書き込み権限が必要です。不正なJSONや型が一致しない保存値については、修正またはバックアップを取ったうえで対象項目を削除してください。
- この機能はゲームの調整用パラメータの管理を想定しています。汎用のセーブデータ管理、インスタンス間同期、ホットリロード、スレッドセーフなファイル管理を提供するものではありません。
- ImGuiの描画と登録・解除は同一スレッドで行うことを前提とします。

## License

ImBynderは、Dear ImGuiと同じMITライセンスの下で公開します。利用・改変・再配布の際は、それぞれのライブラリのライセンスと著作権表示を保持してください。

ImBynderはDear ImGuiの非公式拡張ライブラリであり、Dear ImGuiの公式プロジェクトとは関係ありません。

## Dependencies / Credits

- [Dear ImGui](https://github.com/ocornut/imgui) — Omar Cornut and contributors
- [DirectX Tool Kit](https://github.com/microsoft/DirectXTK) — Microsoft and contributors
- [DirectXMath](https://github.com/microsoft/DirectXMath) — Microsoft and contributors
- [nlohmann/json](https://github.com/nlohmann/json) — Niels Lohmann and contributors ([MIT License](https://github.com/nlohmann/json/blob/develop/LICENSE.MIT))
