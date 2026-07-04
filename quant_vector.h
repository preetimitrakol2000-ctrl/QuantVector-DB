#ifndef QUANT_VECTOR_H
#define QUANT_VECTOR_H

typedef struct QuantizedNode QuantizedNode;
typedef struct QuantStore QuantStore;
QuantStore* init_quant_store();
void pack_float_vector(QuantStore* qs, int id, float* vector);
int scan_nearest_quantized(QuantStore* qs, float* query_vector);

#endif
