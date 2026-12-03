// Put in Assets/Editor. Exports full-HDR lightmapColor, including Bakery's Unity-compatible output.
// Assign the destination AIVERSE path, node and world matrix for each receiver before loading.
#if UNITY_EDITOR
using System;
using System.Collections.Generic;
using System.IO;
using UnityEditor;
using UnityEngine;

public static class AiverseLightmapExport {
    [Serializable] class Page { public int width, height; public string lightmap; }
    [Serializable] class Receiver {
        public string source, model = "";
        public int node = -1, page;
        public float[] world, scaleOffset;
    }
    [Serializable] class Index {
        public int version = 1;
        public string hash = "0000000000000000", mode = "indirect";
        public float rgbmRange = 16;
        public List<Page> pages = new List<Page>();
        public List<Receiver> unityRenderers = new List<Receiver>();
    }

    static byte Quantize(float f) => (byte)Mathf.RoundToInt(255 * Mathf.Clamp01(f));

    static byte[] Encode(Texture2D source, float range) {
        if (source.format != TextureFormat.RGBAHalf && source.format != TextureFormat.RGBAFloat &&
            source.format != TextureFormat.BC6H && source.format != TextureFormat.RGB9e5Float)
            throw new InvalidOperationException("Select full HDR lightmaps. Encoded LDR/RGBM input is unsupported.");
        var previous = RenderTexture.active;
        var rt = RenderTexture.GetTemporary(source.width, source.height, 0, RenderTextureFormat.ARGBFloat, RenderTextureReadWrite.Linear);
        var raw = new Texture2D(source.width, source.height, TextureFormat.RGBAFloat, false, true);
        var png = new Texture2D(source.width, source.height, TextureFormat.RGBA32, false, true);
        try {
            Graphics.Blit(source, rt);
            RenderTexture.active = rt;
            raw.ReadPixels(new Rect(0,0,rt.width,rt.height),0,0,false);
            var colors = raw.GetPixels();
            var pixels = new Color32[colors.Length];
            for (int i = 0; i < colors.Length; ++i) {
                var c = colors[i];
                if (!float.IsFinite(c.r) || !float.IsFinite(c.g) || !float.IsFinite(c.b) || c.maxColorComponent > range)
                    throw new InvalidOperationException("Non-finite or over-range lightmap texel. Check exposure or increase rgbmRange.");
                int alpha = Mathf.Clamp(Mathf.CeilToInt(c.maxColorComponent * 255 / range),1,255);
                float scale = 255f / (range * alpha);
                pixels[i] = new Color32(Quantize(c.r*scale), Quantize(c.g*scale), Quantize(c.b*scale), (byte)alpha);
            }
            png.SetPixels32(pixels);
            png.Apply(false);
            return png.EncodeToPNG();
        } finally {
            RenderTexture.active = previous;
            RenderTexture.ReleaseTemporary(rt);
            UnityEngine.Object.DestroyImmediate(raw);
            UnityEngine.Object.DestroyImmediate(png);
        }
    }

    [MenuItem("Tools/AIVERSE/Export HDR Lightmaps")]
    public static void Export() {
        var root = EditorUtility.OpenFolderPanel("Choose an empty export directory", "", "");
        if (string.IsNullOrEmpty(root)) return;
        if (Directory.GetFileSystemEntries(root).Length != 0) throw new IOException("Choose an empty directory.");
        var index = new Index();
        var maps = LightmapSettings.lightmaps;
        foreach (var r in UnityEngine.Object.FindObjectsByType<MeshRenderer>(FindObjectsSortMode.InstanceID)) {
            int page = r.lightmapIndex;
            if (page < 0 || page >= maps.Length) continue;
            var st = r.lightmapScaleOffset;
            var matrix = r.localToWorldMatrix;
            var values = new float[16];
            for (int i=0; i<16; ++i) values[i] = matrix[i];
            index.unityRenderers.Add(new Receiver { source = GlobalObjectId.GetGlobalObjectIdSlow(r).ToString() + " " + r.name,
                page = page, scaleOffset = new[] {st.x,st.y,st.z,st.w}, world = values });
        }
        if (index.unityRenderers.Count == 0) throw new InvalidOperationException("No baked MeshRenderers.");
        using var digest = System.Security.Cryptography.SHA256.Create();
        foreach (var map in maps) {
            var t = map.lightmapColor;
            if (!t || t.width > 8192 || t.height > 8192) throw new InvalidOperationException("Invalid HDR page.");
            string file = "lm" + index.pages.Count + ".png";
            var png = Encode(t,index.rgbmRange);
            digest.TransformBlock(png,0,png.Length,null,0);
            File.WriteAllBytes(Path.Combine(root,file),png);
            index.pages.Add(new Page {width=t.width, height=t.height, lightmap=file});
        }
        var bindings = System.Text.Encoding.UTF8.GetBytes(JsonUtility.ToJson(index));
        digest.TransformFinalBlock(bindings,0,bindings.Length);
        index.hash = BitConverter.ToString(digest.Hash,0,8).Replace("-","").ToLowerInvariant();
        File.WriteAllText(Path.Combine(root,"lightmap.json"), JsonUtility.ToJson(index,true));
        Debug.Log("Set model, node and world for each exported receiver before loading in AIVERSE.");
    }
}
#endif
