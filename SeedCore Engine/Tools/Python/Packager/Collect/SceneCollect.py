import os
import json

LABEL = "Scene コピー"

EXTENSIONS = {".scene"}


def walk(path, context):
    """
    .scene / .prefab から参照されている Asset ID を集める。次を拾う:
      - payload_map（コンポーネント名 -> payload フィールド表示名の集合）に
        載っているフィールドの Asset ID
      - ネストされたプレハブ (nestedPrefabAssetID) と派生元プレハブ (basePrefabAssetID)
      - インスペクタで設定された String フィールドのうち、既知 Asset の
        パス/ファイル名に一致する値（スクリプトが Scene::Change / Prefab::Spawn /
        Scene::AssetID へ渡す名前をインスペクタで持つ使い方）
    Asset ID は Uint32 だが、シーン JSON の "int" は符号付きで保存されるため
    0xFFFFFFFF でマスクして戻す。
    元ファイルを指す参照はキャッシュを指すように書き換え、書き換えた JSON と
    参照している Asset ID の集合を返す。
    """
    referenced_ids = set()

    def swap(value):
        asset_id = context.cache(value & 0xFFFFFFFF)
        if asset_id:
            referenced_ids.add(asset_id)
        return asset_id - 0x100000000 if asset_id >= 0x80000000 else asset_id

    def walk_fields(fields, payload_names):
        for field in fields:
            string_value = field.get("string", "")
            if string_value and '.' in os.path.basename(string_value):
                stem, ext = os.path.splitext(string_value)
                cache_ext = context.cache_extensions_.get(ext.lower())
                if cache_ext and context.resolve(stem + cache_ext):
                    string_value = stem + cache_ext
                    field["string"] = string_value
                referenced_ids.update(context.resolve(string_value))

            if field.get("name") in payload_names:
                if field.get("is_array"):
                    for child in field.get("children", []):
                        child["int"] = swap(child.get("int", 0))
                else:
                    field["int"] = swap(field.get("int", 0))

            walk_fields(field.get("children", []), ())

    try:
        with open(path, 'r', encoding='utf-8') as f:
            data = json.load(f)
    except Exception:
        print(f"シーン/プレハブの読み込みに失敗しました: {path}")
        return None, referenced_ids

    for node in data.get("nodes", []):
        if "nestedPrefabAssetID" in node:
            node["nestedPrefabAssetID"] = swap(node["nestedPrefabAssetID"])
        for comp in node.get("components", []):
            walk_fields(comp.get("fields", []), context.payload_map.get(comp.get("component"), ()))

    if "basePrefabAssetID" in data:
        data["basePrefabAssetID"] = swap(data["basePrefabAssetID"])
    return data, referenced_ids


def stage(path, data, context):
    if data is None:
        return context.asset(path)
    destination = os.path.relpath(path, context.project_root)
    staged_path = os.path.join(context.staging_dir, destination)
    os.makedirs(os.path.dirname(staged_path), exist_ok=True)
    with open(staged_path, 'w', encoding='utf-8') as f:
        json.dump(data, f, ensure_ascii=False)
    files = [(destination, staged_path)]
    if os.path.exists(path + ".meta"):
        files.append(context.place(path + ".meta"))
    return files


def seed(context):
    paths = []
    scene_dir = os.path.join(context.user_project_root, "Assets", "Scene")
    if os.path.isdir(scene_dir):
        for root, _, files in os.walk(scene_dir):
            for file in files:
                paths.append(os.path.join(root, file))
    return paths


def collect(path, context):
    if os.path.splitext(path)[1].lower() not in EXTENSIONS:
        return context.asset(path), set()
    data, referenced_ids = walk(path, context)
    return stage(path, data, context), referenced_ids
