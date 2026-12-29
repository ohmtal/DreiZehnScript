    RegisterAutoFunction("rl::GetRandomSequence",[](U32 count, S32 min, S32 max)->std::vector<S32> {
        int* rawSeq = LoadRandomSequence(count, min, max);
        if (!rawSeq) return {};
        std::vector<int> vec(rawSeq, rawSeq + count);
        UnloadRandomSequence(rawSeq);
        return vec;
    },{},"Load random values sequence (replace LoadRandomSequence), no values repeated. No unload required.");
