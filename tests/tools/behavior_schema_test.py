#!/usr/bin/env python3
"""Optional authoring-schema preflight; requires Python jsonschema, not an engine dependency."""
import copy
import json
from pathlib import Path
from jsonschema import Draft202012Validator

ROOT = Path(__file__).resolve().parents[2]
schema = json.loads((ROOT / "docs/schemas/ai-authoring.schema.json").read_text())
Draft202012Validator.check_schema(schema)
names = ("planning", "model", "dataset", "director", "environment")
examples = {
    name: json.loads((ROOT / f"examples/libraries/behavior/{name}.json").read_text())
    for name in names
}
validators = {
    name: Draft202012Validator({**schema, "$ref": "#/$defs/" + name})
    for name in names
}
for name, doc in examples.items():
    validator = validators[name]
    validator.validate(doc)
    for key, value in (("unknown", True), ("schema", 2)):
        bad = copy.deepcopy(doc)
        bad[key] = value
        assert not validator.is_valid(bad), (name, key)

checks = (
    ("planning", lambda d: d["definitions"][2]["nodes"][0].update(children=[])),
    ("planning", lambda d: d["definitions"][0].update(root=100)),
    ("model", lambda d: d["actions"][0].update(weights=[0] * 7)),
    ("dataset", lambda d: d["samples"][0].update(id=42)),
    ("director", lambda d: d.update(slew=0)),
    ("environment", lambda d: d.update(requiredTags="01")),
)
for name, change in checks:
    bad = copy.deepcopy(examples[name])
    change(bad)
    assert not validators[name].is_valid(bad), name
shared = json.loads((ROOT / "examples/libraries/behavior/shared-planning.json").read_text())
validators["planning"].validate(shared)
for change in (
    lambda d: d["sharedBudget"].pop("planning"),
    lambda d: d["sharedBudget"].update(learned=-1),
    lambda d: d["capture"].update(labels=[1, 1]),
    lambda d: d["capture"].update(capacity=4097),
):
    bad = copy.deepcopy(shared)
    change(bad)
    assert not validators["planning"].is_valid(bad)
extended = copy.deepcopy(shared)
extended["sharedBudget"].update(motivation=40, group=60)
validators["planning"].validate(extended)
extended["sharedBudget"]["group"] = -1
assert not validators["planning"].is_valid(extended)
print("PASS: 7 valid samples; 21 malformed schema cases rejected")
