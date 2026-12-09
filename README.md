# ImBynder

![C++](https://img.shields.io/badge/C%2B%2B-17%20or%20later-blue)
![Dear ImGui](https://img.shields.io/badge/Dear%20ImGui-Extension-orange)
![License](https://img.shields.io/badge/License-MIT-green)

**An automatic runtime variable inspector for Dear ImGui.**

ImBynderは、`std::unique_ptr` のように直感的に使える、シンプルなポインター風の変数管理システムを目指して開発したDear ImGuiの拡張ライブラリです。

通常の変数を `ImGui::bynder_ptr<T>` に置き換え、`ImGui::make_bynder()` で生成するだけで、値をImGuiに自動登録し、プログラムの実行中に編集できます。

ゲーム開発における座標、移動速度、回転、色、当たり判定などの調整を簡略化し、変数ごとにImGuiの描画コードを書く手間を減らすことを目的としています。UnityのInspectorのような階層型のパラメータ編集をC++のコードから簡単に利用できます。

## JSON Serialization Branch

ImBynderには、通常のランタイムInspector機能に加え、JSONによるパラメータの永続化に対応した別ブランチがあります。

JSON対応版では、従来と同じ `ImGui::make_bynder()` による変数宣言だけで、ImGuiへの登録、保存済みパラメータの読み込み、初期値の保存、ImGuiからの変更時の自動保存を行えます。

```cpp
ImGui::bynder_ptr<float> speed =
    ImGui::make_bynder(this, "Player/Movement/Speed", 5.0f);
```

上記の変数は `Jsons/Player.json` に次の形式で保存されます。

```json
{
    "Movement": {
        "Speed": 5.0
    }
}
```

独自構造体も `DEFINE_JSON_SERIALIZATION(Transform, position, rotation, scale)` のように、保存対象のメンバを一度指定するだけでJSON変換関数を定義できます。

| 機能 | 通常版（メインブランチ） | JSON対応版 |
| --- | --- | --- |
| ランタイムInspector | 対応 | 対応 |
| 階層表示・自動登録解除 | 対応 | 対応 |
| JSONの自動読み込み・保存 | 非対応 | 対応 |
| 独自構造体のJSON変換マクロ | 非対応 | 対応 |
| nlohmann/jsonへの依存 | なし | あり |

JSON対応版を使用する場合は、[ブランチ一覧](https://github.com/iiiiiinnnnnnnn/ImBynder/branches) からJSON対応ブランチへ切り替え、そのブランチのREADMEを参照してください。

JSON対応版では、MSVCの標準準拠プリプロセッサ（`/Zc:preprocessor`）を有効にする必要があります。通常版には、このJSON機能による追加の設定は不要です。

## Screenshots

### コードの記述例（Visual Studio）

![Visual StudioでのImBynderの使用例](Docs/vs.png)

### 実行中の編集画面（Dear ImGui）

![ImBynderの階層型パラメータ編集画面](Docs/demo.png)

## Features

- `bynder_ptr<T>` と `make_bynder()` による変数の自動登録
- オブジェクトの破棄に合わせた自動登録解除（RAII）
- 実行中の値をリアルタイムに編集
- `/` 区切りのパスによるカテゴリの自動生成
- オブジェクト単位の管理と複数インスタンスの識別
- 型に応じたImGuiウィジェットの自動選択
- DirectXTK SimpleMath、標準コンテナ、独自構造体への対応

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
        ImGui::make_bynder(this, "Player/Status/Name", std::string("Player1"));

    ImGui::bynder_ptr<bool> invincible =
        ImGui::make_bynder(this, "Player/Status/Invincible", false);
};
```

ImGuiのフレーム内で、ImBynderの管理ウィンドウを毎フレーム描画します。

```cpp
ImBynderManager::Draw();
```

個々の変数について描画関数を呼び出す必要はありません。

## GUIの編集可否

editable は既定で true です。通常の変数では指定する必要はありません。
GUIから編集させない変数だけ、make_bynder() の第4引数に false を指定します。

~~~cpp
ImGui::bynder_ptr<float> speed =
    ImGui::make_bynder(this, "Player/Speed", 5.0f);

ImGui::bynder_ptr<int> health =
    ImGui::make_bynder(this, "Player/Health", 100, false);

ImGui::bynder_ptr<std::string> name =
    ImGui::make_bynder(this, "Player/Name", "Player1", false);

ImGui::bynder_ptr<std::wstring> title =
    ImGui::make_bynder(this, "Player/Title", L"Hero", false);
~~~

生成後も、公開メンバ editable への代入で編集可否を切り替えられます。
描画のたびに現在の値を参照するため、再登録は不要です。

~~~cpp
speed.editable = false;
speed.editable = true;
speed.editable = isDebugMode;

// GUIで編集できない間も、コードからの読み書きは可能
health = 80;
int currentHealth = health.get();
health.get() -= 10;
~~~

編集不可の項目は、値を表示したままウィジェットを無効化します。
構造体やコンテナでは、その項目内のウィジェットも対象になります。
独自の描画処理を追加する場合は、ImGuiの無効状態を尊重してください。
描画関数内で直接値を代入するなどの独自処理までは制限しません。

登録先には値と editable のアドレスが保持されるため、bynder_ptr のコピー・ムーブは禁止しています。
make_bynder() の戻り値からの初期化は、C++17のコピー省略により利用できます。

## API Reference

### `ImGui::bynder_ptr<T>`

ImGuiと連動する値を所有・管理するテンプレートクラスです。`T` に管理したい値の型を指定します。

```cpp
ImGui::bynder_ptr<float> speed =
    ImGui::make_bynder(this, "Player/Movement/Speed", 5.0f);
```

ポインター風の演算子で内部の値にアクセスできます。`std::unique_ptr` と似た記法ですが、所有権の移動や `reset()` などを提供する汎用スマートポインターではありません。

### `ImGui::make_bynder(owner, name, value)`

値を生成し、ImBynderに自動登録します。戻り値は `ImGui::bynder_ptr<T>` です。

| 引数 | 説明 |
| --- | --- |
| `owner` | 所有者のアドレス。メンバ変数の場合は `this` を渡します。 |
| `name` | ImGuiでの表示名。`/` でカテゴリを区切ります。 |
| `value` | 初期値。この引数から型が推論されます。 |

```cpp
ImGui::bynder_ptr<int> hp =
    ImGui::make_bynder(this, "Player/Status/HP", 100);

ImGui::bynder_ptr<float> speed =
    ImGui::make_bynder(this, "Player/Movement/Speed", 5.0f);

ImGui::bynder_ptr<std::string> name =
    ImGui::make_bynder(this, "Player/Status/Name", std::string("Player1"));
```

`5.0f` は `float`、`5.0` は `double` として推論されます。文字列リテラル用のオーバーロードを利用する場合は `"Player1"` を直接渡すこともできます。

### `operator*()` — 値の参照

内部の値を参照として取得します。読み取りと書き込みの両方に使用できます。

```cpp
float currentSpeed = *speed;
*speed = 8.0f;
*hp -= 10;
```

### `operator->()` — メンバへのアクセス

構造体やクラスが持つメンバ変数・メンバ関数を、通常のポインターと同じ記法で使用できます。

```cpp
ImGui::bynder_ptr<DirectX::SimpleMath::Vector3> position =
    ImGui::make_bynder(
        this,
        "Player/Transform/Position",
        DirectX::SimpleMath::Vector3::Zero);

position->x = 10.0f;
position->y += 1.0f;

name->append("_01");
```

### `operator T&()` / `operator const T&()` — 暗黙の型変換

対応する演算や関数呼び出しでは、通常の変数に近い記法で内部の値を使用できます。

```cpp
float currentSpeed = speed;
float distance = speed * deltaTime;

if (hp <= 0)
{
    hp = 0;
}
```

テンプレートの型推論や一部の演算子では暗黙の変換が使用されないことがあるため、その場合は `*speed` のように明示的に参照を取得してください。

### `operator=()` — 値の変更

内部の値を書き換えます。登録情報は維持され、ImGuiにも変更が反映されます。

```cpp
speed = 12.0f;
hp = 100;
name = std::string("Player2");
```

`bynder_ptr` 同士のコピー代入・ムーブ代入はできません。値だけをコピーする場合は `*` を使用します。

```cpp
*speed = *otherSpeed;
```

### `ImBynderManager::Draw()` — 管理ウィンドウの描画

登録された値をまとめて表示します。Dear ImGuiのフレーム内で毎フレーム一度呼び出してください。

```cpp
ImGui::NewFrame();

ImBynderManager::Draw();

ImGui::Render();
```

上記は描画順序の例です。実際には使用中のプラットフォーム・レンダラーバックエンドのNewFrame処理と描画処理も必要です。

### 自動登録・登録解除

`bynder_ptr` の生成時に自動登録され、デストラクタで登録が解除されます。所有するオブジェクトが破棄されると、そのメンバ変数も編集画面から削除されます。

```cpp
{
    Player player;
    // playerの生存中は登録済みの値を編集可能
}
// playerの破棄に伴って自動登録解除
```

`Init()` や `Update()` で変数ごとの登録処理を呼び出す必要はありません。

### Hierarchical View

登録パスの `/` によって階層が自動生成されます。以下は表示構造の例です（並び順は実装に依存します）。

```text
Bynder Manager
└─ Player
   ├─ Movement
   │  ├─ Speed        5.0
   │  └─ JumpPower    10.0
   └─ Status
      ├─ HP           100
      ├─ Name         Player1
      └─ Invincible   false
```

同じカテゴリに複数のオブジェクトが登録されている場合は、所有者のアドレスによってインスタンスを区別します。

## Supported Types

| Type | Widget / Editing |
| --- | --- |
| `bool` | Checkbox |
| 整数型（符号付き・符号なし） | DragScalar |
| `float`, `double`, `long double` | DragFloat / DragScalar（long doubleはdouble経由） |
| `std::string`, `std::wstring` | InputText |
| `Vector2`, `Vector3`, `Vector4` | 成分編集 |
| `Color` | RGBA ColorEdit4 |
| `Quaternion`, `Plane` | 4成分編集 |
| `Matrix` | 4×4行列編集 |
| `Rectangle`, `Ray`, `Viewport` | メンバごとの編集 |
| `XMFLOAT2`, `XMFLOAT3`, `XMFLOAT4`, `XMFLOAT4X4` | 成分編集 |
| `ImVec2`, `ImVec4` | 成分編集 |
| `BoundingBox`, `BoundingSphere`, `BoundingOrientedBox`, `BoundingFrustum` | メンバごとの編集 |
| `std::vector`, `std::array` | 既存要素の編集 |
| `std::optional` | 内部の値の編集（対応型では有効・無効の切り替え） |
| `enum`, `enum class` | 選択肢の定義によるComboBox |
| 独自構造体・クラス | カスタム描画 |

### DirectXTK SimpleMath

```cpp
using namespace DirectX::SimpleMath;

class Object
{
private:
    ImGui::bynder_ptr<Vector3> position =
        ImGui::make_bynder(this, "Object/Transform/Position", Vector3::Zero);

    ImGui::bynder_ptr<Color> color =
        ImGui::make_bynder(this, "Object/Render/Color", Color(1, 1, 1, 1));
};
```

### Custom Structures

独自の型は `ImBynderDraw::Custom<T>` を特殊化することで対応できます。

```cpp
struct Transform
{
    DirectX::SimpleMath::Vector3 position{};
    DirectX::SimpleMath::Vector3 rotation{};
    DirectX::SimpleMath::Vector3 scale = DirectX::SimpleMath::Vector3::One;
};

template<>
struct ImBynderDraw::Custom<Transform>
{
    static void Draw(const char* name, Transform& value)
    {
        if (ImGui::TreeNode(name))
        {
            ImBynderDraw::Draw("Position", value.position);
            ImBynderDraw::Draw("Rotation", value.rotation);
            ImBynderDraw::Draw("Scale", value.scale);

            ImGui::TreePop();
        }
    }
};

class GameObject
{
private:
    ImGui::bynder_ptr<Transform> transform =
        ImGui::make_bynder(this, "GameObject/Transform", Transform{});
};
```

カスタム描画の定義は、その型の登録より前に配置してください。各メンバの型に適したウィジェットが自動的に選択されます。

### `ImBynderDraw::Draw(name, value)` — 型に応じた編集ウィジェットの描画

値の型を判別し、対応するImGuiウィジェットを描画します。独自構造体のカスタム描画などで利用します。

```cpp
ImBynderDraw::Draw("Position", value.position);
ImBynderDraw::Draw("Speed", value.speed);
```

この関数は値を管理システムに登録するものではありません。毎フレームの描画処理内で使用します。

### `ImBynderDraw::EnumItems<T>` — 列挙型の選択肢

列挙型の値と表示名を定義すると、コンボボックスから選択できるようになります。

```cpp
enum class PlayerState
{
    Idle,
    Walk,
    Run
};

template<>
struct ImBynderDraw::EnumItems<PlayerState>
{
    inline static constexpr std::array<
        std::pair<PlayerState, const char*>, 3> values =
    {{
        { PlayerState::Idle, "Idle" },
        { PlayerState::Walk, "Walk" },
        { PlayerState::Run, "Run" }
    }};
};
```

定義後は通常の型と同様に登録できます。

```cpp
ImGui::bynder_ptr<PlayerState> state =
    ImGui::make_bynder(this, "Player/Status/State", PlayerState::Idle);
```

## Installation

ImBynderには、バージョンの違いによる互換性の問題を減らすため、Dear ImGuiを同梱しています。原則として同梱されているバージョンを使用してください。

1. このリポジトリをダウンロード、またはクローンします。
2. ImBynderのヘッダーと、同梱されているDear ImGuiのソースをプロジェクトに追加します。
3. ImBynderおよびDear ImGuiのインクルードパスを設定し、ImGui本体の `.cpp` と使用するバックエンドの `.cpp` をコンパイル対象に追加します。
4. 文字列編集用の `misc/cpp/imgui_stdlib.cpp` もコンパイル対象に追加します。
5. DirectXTKの `SimpleMath.h` とDirectXMathの `DirectXCollision.h` が参照できるようにします。
6. `ImBynder.h` をインクルードし、ImGuiのフレーム内で `ImBynderManager::Draw()` を呼び出します。

既にDear ImGuiが導入されているプロジェクトでは、同梱版と既存版を二重にコンパイルしないようにしてください。別バージョンのDear ImGuiを使用する場合、互換性は保証されません。

ImGui本体の初期化やバックエンドの設定は、[Getting Started](https://github.com/ocornut/imgui/wiki/Getting-Started) を参照してください。

## Requirements

- C++17以降
- Dear ImGui（同梱）
- Windows / DirectXTK / DirectXMath（現行のWindows・SimpleMath対応実装）

## Notes

- `bynder_ptr` が保持する値とImGuiで編集する値は同一です。別途コピーや同期処理は不要です。
- 登録済みの値のアドレスを維持するため、現行の `bynder_ptr` はコピー・ムーブを禁止しています。
- コンテナの編集は既存要素が対象であり、追加・削除には未対応です。
- 行列、Quaternion、当たり判定などの値の妥当性は利用側で管理してください。
- ImGuiの描画と登録・解除は同一スレッドで行うことを前提とします。
- 登録順の表示は今後の改善項目です。

## License

ImBynderは、Dear ImGuiと同じMITライセンスの下で公開します。

個人利用・商用利用・改変・再配布が可能です。利用および再配布の際は、MITライセンスに従い、著作権表示とライセンス文を保持してください。ImBynderのライセンス全文はリポジトリの `LICENSE` を参照してください。

同梱されているDear ImGuiは、Dear ImGui自身のMITライセンスに従います。同梱の `LICENSE.txt` および既存の著作権表示を保持してください。

その他の依存ライブラリには、それぞれのライセンスが適用されます。

ImBynderはDear ImGuiの非公式拡張ライブラリであり、Dear ImGuiの公式プロジェクトとは関係ありません。

## Dependencies / Credits

- [Dear ImGui](https://github.com/ocornut/imgui) — Omar Cornut and contributors ([MIT License](https://github.com/ocornut/imgui/blob/master/LICENSE.txt))
- [DirectX Tool Kit](https://github.com/microsoft/DirectXTK) — Microsoft and contributors
- [DirectXMath](https://github.com/microsoft/DirectXMath) — Microsoft and contributors
