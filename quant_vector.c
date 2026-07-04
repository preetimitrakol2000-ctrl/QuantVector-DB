#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DIM 4
#define SCALE_FACTOR 127.0f

typedef struct {
    int doc_id;
    char quantized_coords[DIM];
} QuantizedNode;

typedef struct {
    QuantizedNode warehouse[16];
    int count;
} QuantStore;

#ifdef _WIN32
    __declspec(dllexport) QuantStore* init_quant_store();
    __declspec(dllexport) void pack_float_vector(QuantStore* qs, int id, float* vector);
    __declspec(dllexport) int scan_nearest_quantized(QuantStore* qs, float* query_vector);
#endif

QuantStore* init_quant_store() {
    QuantStore* qs = (QuantStore*)malloc(sizeof(QuantStore));
    qs->count = 0;
    return qs;
}

void pack_float_vector(QuantStore* qs, int id, float* vector) {
    int idx = qs->count;
    qs->warehouse[idx].doc_id = id;
    for (int i = 0; i < DIM; i++) {
        // Scalar quantization: mapping float range [-1.0, 1.0] to integer bounds [-127, 127]
        float val = vector[i];
        if (val > 1.0f) val = 1.0f;
        if (val < -1.0f) val = -1.0f;
        qs->warehouse[idx].quantized_coords[i] = (char)(val * SCALE_FACTOR);
    }
    qs->count++;
}

int scan_nearest_quantized(QuantStore* qs, float* query_vector) {
    char q_quantized[DIM];
    for (int i = 0; i < DIM; i++) q_quantized[i] = (char)(query_vector[i] * SCALE_FACTOR);

    int best_id = -1;
    long best_score = 2e9; // Track minimum dot product distance bounds

    for (int i = 0; i < qs->count; i++) {
        long current_distance = 0;
        for (int d = 0; d < DIM; d++) {
            int diff = qs->warehouse[i].quantized_coords[d] - q_quantized[d];
            current_distance += (diff * diff);
        }
        if (current_distance < best_score) {
            best_score = current_distance;
            best_id = qs->warehouse[i].doc_id;
        }
    }
    return best_id;
}
