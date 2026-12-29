// Models of Warcraft III that Fledge reads (engine/render/ModelFiles.cpp), as bytes and as text, whole and spoiled. The recorded result
// is that of the C++ that the Fledge code took the place of.
#include "model_digest.h"
#include <map>
using namespace modeldigest;

static bool beside(const std::string& path, std::string& out) {
    if (path != "u/m/T.tga" && path != "u/textures/a.tga" && path != "u/m/b.png" && path != "ReplaceableTextures/Cliff/Cliff0.blp" &&
        path != "u/m/bad.tga")
        return false;
    out = path == "u/m/bad.tga" ? "no picture" : picture();
    return true;
}
static const char* const kPictures[] = {"T.tga", "Textures\\A.tga", "x\\b.blp", "bad.tga", "none.blp", ""};
static const char* const kNames[] = {"Stand - 1", "Walk", "stand", "Attack", ""};

static std::string padded(std::string s, size_t size) {
    s.resize(size, '\0');
    return s;
}
static std::string sized(const std::string& s) {
    std::string out;
    put(out, uint32_t(s.size() + 4));
    return out + s;
}
static std::string chunk(const char* name, const std::string& s) {
    std::string out = name;
    put(out, uint32_t(s.size()));
    return out + s;
}
static void floats(std::string& to, int count) {
    for (; count > 0; --count) put(to, unit());
}

struct Shape { // the numbers that both kinds of files use
    int objects = 1 + below(5), sequences = below(4), globals = below(3), textures = below(7), materials = below(4);
};
static std::vector<int> frames() {
    std::vector<int> out;
    int at = below(3) ? 0 : below(900);
    for (int n = 1 + below(7); n > 0; --n) {
        out.push_back(at);
        at += below(12) ? 1 + below(500) : 0;
    }
    return out;
}

static std::string track(const char* tag, int parts, bool whole = false) {
    const auto keys = frames();
    const int join = below(4);
    std::string out = tag;
    put(out, uint32_t(keys.size()));
    put(out, uint32_t(join));
    put(out, int32_t(below(3) ? -1 : below(3)));
    for (const int f : keys) {
        put(out, int32_t(f));
        for (int n = join > 1 ? 3 : 1; n > 0; --n) {
            if (whole) put(out, uint32_t(below(4)));
            else floats(out, parts);
        }
    }
    return out;
}
static std::string object(int id) {
    std::string out = padded(below(9) ? "part" + std::to_string(id) : "", 80);
    put(out, int32_t(below(12) ? id : below(3)));
    put(out, int32_t(below(3) ? below(6) - 1 : -1));
    put(out, uint32_t(below(6) ? 0 : 1u << below(9)));
    if (below(2)) out += track("KGTR", 3);
    if (below(2)) out += track("KGRT", 4);
    if (below(3) == 0) out += track("KGSC", 3);
    return sized(out);
}

static std::string mdx() {
    const Shape s;
    const int version = below(2) ? 800 : 900 + 100 * below(3);
    std::string file = "MDLX", v, part;
    put(v, version);
    file += chunk("VERS", v);
    for (int i = 0; i < s.sequences; ++i) {
        part += padded(kNames[below(5)], 80);
        const int from = below(2000);
        put(part, from);
        put(part, from + below(1500) - (below(9) ? 0 : 200));
        put(part, 1.f);
        put(part, uint32_t(below(2)));
        part += std::string(36, '\0');
    }
    file += chunk("SEQS", part);
    part.clear();
    for (int i = 0; i < s.globals; ++i) put(part, int32_t(below(9) ? 100 + below(900) : 0));
    file += chunk("GLBS", part);
    part.clear();
    for (int i = 0; i < s.textures; ++i) {
        const int kinds[] = {1, 1, 2, 2, 11, 31, 5};
        put(part, uint32_t(below(2) ? 0 : kinds[below(7)]));
        part += padded(kPictures[below(6)], 260);
        put(part, uint32_t(below(4)));
    }
    file += chunk("TEXS", part);
    part.clear();
    for (int i = 0; i < s.materials; ++i) {
        std::string material, layers;
        put(material, 0);
        put(material, 0);
        if (version > 800 && version < 1100) material += padded(below(2) ? "Shader_HD_DefaultUnit" : "", 80);
        const int count = below(5);
        for (int l = 0; l < count; ++l) {
            std::string layer;
            put(layer, uint32_t(below(6)));
            put(layer, uint32_t(below(3) ? 0 : below(32)));
            put(layer, int32_t(below(8) - 1));
            put(layer, -1);
            put(layer, 0);
            put(layer, below(3) ? 1.f : unit());
            if (version > 800) floats(layer, 6);
            if (version >= 1100) {
                put(layer, uint32_t(below(2)));
                const int pictures = below(5);
                put(layer, uint32_t(pictures));
                for (int p = 0; p < pictures; ++p) {
                    put(layer, int32_t(below(8) - 1));
                    put(layer, uint32_t(p));
                    if (below(6) == 0) layer += track("KMTF", 1, true);
                }
            }
            if (below(4) == 0) layer += track("KMTF", 1, true);
            if (below(4) == 0) layer += track("KMTA", 1);
            layers += sized(layer);
        }
        std::string head = "LAYS";
        put(head, uint32_t(count));
        part += sized(material + head + layers);
    }
    file += chunk("MTLS", part);
    part.clear();
    for (int g = 1 + below(3); g > 0; --g) {
        std::string geoset;
        const int vertices = below(12) ? 3 + below(30) : 260;
        const auto list = [&](const char* tag, int count) {
            geoset += tag;
            put(geoset, uint32_t(count));
        };
        list("VRTX", vertices);
        for (int i = 0; i < vertices * 3; ++i) put(geoset, unit() * 200);
        list("NRMS", below(6) ? vertices : 1);
        floats(geoset, geoset[geoset.size() - 4] == 1 ? 3 : vertices * 3);
        const int faces = 1 + below(3), corners = 6 * (1 + below(vertices / 2));
        list("PTYP", faces);
        for (int i = 0; i < faces; ++i) put(geoset, uint32_t(below(4) ? 4 : 3 + below(4)));
        list("PCNT", faces);
        for (int i = 0; i < faces; ++i) put(geoset, uint32_t(corners / 3));
        list("PVTX", corners);
        for (int i = 0; i < corners; ++i) put(geoset, uint16_t(below(vertices)));
        const int groups = below(9) ? 1 + below(9) : 200;
        list("GNDX", vertices);
        for (int i = 0; i < vertices; ++i) geoset += char(below(groups + (below(20) == 0)));
        list("MTGC", groups);
        std::vector<int> sizes;
        int bones = 0;
        for (int i = 0; i < groups; ++i) {
            sizes.push_back(below(30) ? 1 + below(4) : below(7));
            bones += sizes.back();
            put(geoset, uint32_t(sizes.back()));
        }
        list("MATS", bones);
        for (int i = 0; i < bones; ++i) put(geoset, uint32_t(below(s.objects + 1)));
        put(geoset, int32_t(below(s.materials + 1)));
        put(geoset, 0);
        put(geoset, 0);
        if (version > 800) {
            put(geoset, int32_t(below(5) == 0));
            geoset += padded("lod", 80);
        }
        geoset += std::string(28, '\0');
        put(geoset, uint32_t(1));
        geoset += std::string(28, '\0');
        if (below(4) == 0) {
            list("TANG", vertices);
            floats(geoset, vertices * 4);
        }
        if (below(4) == 0) {
            list("SKIN", vertices * 8);
            for (int i = 0; i < vertices * 8; ++i) geoset += char(i % 8 < 4 ? below(s.objects + 1) : below(3) ? below(256) : 0);
        }
        list("UVAS", 1 + below(2));
        for (int sets = geoset[geoset.size() - 4]; sets > 0; --sets) {
            list("UVBS", vertices);
            floats(geoset, vertices * 2);
        }
        part += sized(geoset);
    }
    file += chunk("GEOS", part);
    part.clear();
    for (int i = below(3); i > 0; --i) {
        std::string visible;
        put(visible, below(2) ? 1.f : 0.f);
        put(visible, 0);
        floats(visible, 3);
        put(visible, int32_t(below(3)));
        if (below(2)) visible += track("KGAO", 1);
        if (below(3) == 0) visible += track("KGAC", 3);
        part += sized(visible);
    }
    file += chunk("GEOA", part);
    std::string bones, helpers, events, shapes, attachments, lights;
    for (int i = 0; i < s.objects; ++i) {
        const std::string o = object(i);
        switch (below(6)) {
            case 0: helpers += o; break;
            case 1:
                events += o + "KEVT";
                put(events, uint32_t(1));
                put(events, -1);
                put(events, 5);
                break;
            case 2: {
                const uint32_t kind = uint32_t(below(4));
                shapes += o;
                put(shapes, kind);
                floats(shapes, (kind == 2 ? 3 : 6) + (kind > 1));
                break;
            }
            case 3: attachments += sized(o + "more"); break;
            case 4: lights += sized(o); break;
            default: bones += o + std::string(8, '\0');
        }
    }
    file += chunk("BONE", bones) + chunk("HELP", helpers) + chunk("EVTS", events) + chunk("CLID", shapes) + chunk("ATCH", attachments);
    if (below(2)) file += chunk("LITE", lights);
    part.clear();
    for (int i = below(4) ? s.objects : below(3); i > 0; --i)
        for (int k = 0; k < 3; ++k) put(part, unit() * 100);
    return file + chunk("PIVT", part);
}

static std::string list(int count) {
    std::string out = "{ ";
    for (; count > 0; --count) out += number(unit()) + (count > 1 ? ", " : " ");
    return out + "}";
}
static std::string written(const std::string& name, int parts) {
    const char* joins[] = {"DontInterp", "Linear", "Hermite", "Bezier"};
    const int join = below(4);
    const auto value = [&] { return parts > 1 ? list(parts) : number(unit()); };
    const auto keys = frames();
    std::string out = name + " " + std::to_string(keys.size()) + " {\n " + joins[join] + ",\n";
    if (below(3) == 0) out += " GlobalSeqId " + std::to_string(below(3)) + ",\n";
    for (const int f : keys) {
        out += " " + std::to_string(f) + ": " + value() + ",\n";
        if (join > 1) out += "  InTan " + value() + ",\n  OutTan " + value() + ",\n";
    }
    return out + "}\n";
}

static std::string mdl() {
    const Shape s;
    const auto num = [](int n) { return std::to_string(n); };
    std::string f = "// text\nVersion {\n\tFormatVersion " + num(below(2) ? 800 : 1000) + ",\n}\nSequences " + num(s.sequences) + " {\n";
    for (int i = 0; i < s.sequences; ++i) {
        const int from = below(2000);
        f += " Anim \"" + std::string(kNames[below(5)]) + "\" {\n  Interval { " + num(from) + ", " + num(from + below(1500)) + " },\n" +
             (below(2) ? "  NonLooping,\n" : "") + " }\n";
    }
    f += "}\nGlobalSequences 2 {\n";
    for (int i = 0; i < s.globals; ++i) f += " Duration " + num(below(9) ? 100 + below(900) : 0) + ",\n";
    f += "}\nTextures {\n";
    for (int i = 0; i < s.textures; ++i)
        f += " Bitmap {\n  Image \"" + std::string(kPictures[below(6)]) + "\",\n" + (below(2) ? "  ReplaceableId " + num(below(4)) + ",\n" : "") +
             (below(2) ? "  WrapWidth,\n" : "") + (below(2) ? "  WrapHeight,\n" : "") + " }\n";
    f += "}\nMaterials {\n";
    for (int i = 0; i < s.materials; ++i) {
        const char* filters[] = {"None", "Transparent", "Blend", "Additive", "AddAlpha", "Modulate", "Odd"};
        f += " Material {\n" + std::string(below(6) ? "" : "  Shader \"x_hd\",\n");
        for (int l = below(4); l > 0; --l)
            f += "  Layer {\n   FilterMode " + std::string(filters[below(7)]) + ",\n" + (below(3) ? "" : "   Unshaded,\n") + (below(3) ? "" : "   TwoSided,\n") +
                 (below(5) ? "   static TextureID " + num(below(7)) + ",\n" : written("TextureID", 1)) + (below(3) ? "" : "   static Alpha " + number(unit()) + ",\n") + "  }\n";
        f += " }\n";
    }
    f += "}\n";
    for (int g = 1 + below(2); g > 0; --g) {
        const int vertices = 3 + below(12);
        f += "Geoset {\n";
        for (const char* name : {"Vertices", "Normals", "TVertices"}) {
            if (below(12) == 0) continue;
            f += std::string(" ") + name + " " + num(vertices) + " {\n";
            for (int i = 0; i < vertices; ++i) f += "  " + list(name[0] == 'T' ? 2 : 3) + ",\n";
            f += " }\n";
        }
        if (below(4) == 0) {
            f += " Tangents " + num(vertices) + " {\n";
            for (int i = 0; i < vertices; ++i) f += list(4) + ",\n";
            f += " }\n";
        }
        const int groups = 1 + below(5);
        f += " VertexGroup {\n";
        for (int i = 0; i < vertices; ++i) f += "  " + num(below(groups)) + ",\n";
        f += " }\n";
        if (below(5) == 0) {
            f += " SkinWeights " + num(vertices) + " {\n";
            for (int i = 0; i < vertices * 8; ++i) f += num(i % 8 < 4 ? below(3) : below(300)) + ",";
            f += " }\n";
        }
        f += " Faces 1 9 {\n  " + std::string(below(6) ? "Triangles" : below(2) ? "TriangleStrip" : "Lines") + " {\n   {";
        for (int i = 3 * (1 + below(9)); i > 0; --i) f += num(below(vertices)) + (i > 1 ? ", " : " ");
        f += "},\n  }\n }\n Groups " + num(groups) + " 9 {\n";
        for (int i = 0; i < groups; ++i) {
            f += "  Matrices { ";
            for (int k = below(9) ? 1 + below(3) : below(6); k > 0; --k) f += num(below(s.objects + 1)) + ", ";
            f += "},\n";
        }
        f += " }\n MaterialID " + num(below(s.materials + 1)) + ",\n" + (below(6) ? "" : " LevelOfDetail 1,\n") + "}\n";
    }
    if (below(3) == 0) f += "GeosetAnim {\n " + (below(2) ? "static Alpha " + num(below(2)) + ",\n" : written("Alpha", 1)) + " GeosetId 0,\n}\n";
    const char* kinds[] = {"Bone", "Helper", "Attachment", "Light", "EventObject"};
    for (int i = 0; i < s.objects; ++i) {
        f += std::string(kinds[below(9) ? below(3) : below(5)]) + " \"part" + num(i) + "\" {\n" + (below(5) ? " ObjectId " + num(i) + ",\n" : "");
        if (below(2)) f += " Parent " + num(below(s.objects)) + ",\n";
        if (below(2)) f += written("Translation", 3);
        if (below(2)) f += written("Rotation", 4);
        if (below(3) == 0) f += written("Scaling", 3);
        f += std::string(below(6) ? "" : " Billboarded,\n") + (below(6) ? "" : " DontInherit { Rotation },\n") + "}\n";
    }
    f += "PivotPoints " + num(s.objects) + " {\n";
    for (int i = 0; i < s.objects; ++i) f += " " + list(3) + ",\n";
    return f + "}\n";
}

int main() {
    const struct { const char* path; std::string (*file)(); Loader load; } formats[] = {{"u/m/a.mdx", mdx, loadMdx}, {"u/m/a.mdl", mdl, loadMdl}};
    for (const auto& f : formats) {
        Counts counts;
        for (int i = 0; i < 3000; ++i) {
            std::string file = f.file();
            if (i % 3 == 0) spoil(file);
            // A byte 0 in text: the C++ never came to an end.
            if (f.load == loadMdl) std::erase(file, '\0');
            load(f.load, f.path, file, beside, counts);
        }
        std::printf("model_mdx: %s: %d read, %d refused, %08x %08x\n", f.path, counts.read, counts.refused, hash, loose);
    }
#ifdef __clang__   // it makes the arguments of a call, and with them the random files, in another order
    const uint32_t want = 0xeb028c53u;
#else
    const uint32_t want = 0x2b3cef85u;
#endif
    return hash == want ? 0 : 1;
}
