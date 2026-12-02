# Stage 4.8B

7a2c5344db7ecab75acc3ebf4d11723edb63d13a adds transactional CPU scrolling remap for matching grid/volume/cascade/dimensions/spacing and integer-cell origin shift. Maps new probe indices to old indices, UINT32_MAX for exposed cells; tracks reused/fresh counts and memory budget. No actual atlas copy, metadata remap, history publication or camera runtime yet. Large jumps naturally produce no overlap. No builds/tests or main merge. Next: GPU atlas remap and metadata scrolling.
