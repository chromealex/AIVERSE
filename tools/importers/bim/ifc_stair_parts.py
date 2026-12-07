"""Explicit aggregate stair parts; rectangular solid evidence, not accessibility."""
from collections import defaultdict, Counter
import math

MAX_PARTS = 2048
EPS = 1e-6


def part_kind(entity):
    kind = getattr(entity, 'PredefinedType', None)
    if entity.is_a('IfcSlab') and kind == 'LANDING':
        return 'landing'
    if entity.is_a('IfcRailing'):
        return {'HANDRAIL': 'handrail', 'GUARDRAIL': 'guardrail', 'BALUSTRADE': 'balustrade'}.get(kind)
    return None


def valid_bounds(bounds):
    return (len(bounds) == 6 and all(math.isfinite(v) for v in bounds) and
            all(math.isfinite(bounds[j]-bounds[i]) and bounds[j]-bounds[i] > EPS
                for i,j in ((0,2),(1,3),(4,5))))


def stair_parts(relations, accepted_stairs, void_hosts, occupied_ids, prism, guid):
    """Only direct IfcRelAggregates ownership. No proximity or complete inventory claim."""
    if len(relations) > 65536:
        raise ValueError('IFC aggregate relation budget')
    members = defaultdict(list)
    edges = 0
    for rel in relations:
        parent = rel.RelatingObject
        for child in rel.RelatedObjects:
            edges += 1
            if edges > 65536:
                raise ValueError('IFC aggregate edge budget')
            if child.is_a('IfcRailing') or (child.is_a('IfcSlab') and part_kind(child) == 'landing'):
                members[child.id()].append((parent,child))
    relevant = [group for group in members.values() if any(p.id() in accepted_stairs for p,_ in group)]
    if len(relevant) > MAX_PARTS:
        raise ValueError('stair part budget')
    ids = Counter(guid(group[0][1]) for group in relevant)
    rows, diagnostics = [], []
    for group in relevant:
        parent, child = group[0]
        ident = guid(child)
        try:
            if len(group) != 1 or parent.id() not in accepted_stairs or not parent.is_a('IfcStair'):
                raise ValueError('ambiguous stair part ownership')
            if ids[ident] != 1 or ident in occupied_ids:
                raise ValueError('duplicate stair part identity')
            kind = part_kind(child)
            if kind is None:
                raise ValueError('unsupported explicit railing type')
            if child.id() in void_hosts or getattr(child, 'HasOpenings', ()) or getattr(child, 'ContainedInStructure', ()):
                raise ValueError('part has openings or independent spatial containment')
            bounds = prism(child)
            if not valid_bounds(bounds):
                raise ValueError('invalid rectangular part bounds')
            rows.append(dict(id=ident, connectorId=accepted_stairs[parent.id()], kind=kind,
                             source='ifc-aggregate-rectangular-solid', bounds=list(bounds)))
        except Exception as exc:
            diagnostics.append(dict(id=ident, type=child.is_a(), reason=str(exc) if isinstance(exc, ValueError)
                                    else 'unsupported stair part representation'))
    return sorted(rows,key=lambda r:r['id']), sorted(diagnostics,key=lambda r:(r['id'],r['reason']))
