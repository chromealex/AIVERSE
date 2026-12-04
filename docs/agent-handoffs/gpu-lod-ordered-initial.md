# GPU LOD ordered runs

Base a6a406bb3. Group only consecutive surviving geometry ranges in their actual sorted order, decode each dither mask into its instance row and retain original sparse arguments for retry. Verify ordered output and compare with conventional instancing in both 32 and 64 segment scenes. Checks pending.
