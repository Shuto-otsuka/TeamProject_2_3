import os
from Packager.Collect import SceneCollect

LABEL = "Prefab コピー"

EXTENSIONS = {".prefab"}


def seed(context):
    paths = []
    prefab_dir = os.path.join(context.user_project_root, "Assets", "Prefab")
    if os.path.isdir(prefab_dir):
        for root, _, files in os.walk(prefab_dir):
            for file in files:
                paths.append(os.path.join(root, file))
    return paths


def collect(path, context):
    if os.path.splitext(path)[1].lower() not in EXTENSIONS:
        return context.asset(path), set()
    data, referenced_ids = SceneCollect.walk(path, context)
    return SceneCollect.stage(path, data, context), referenced_ids
