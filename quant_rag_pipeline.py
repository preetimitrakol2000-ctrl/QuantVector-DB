from quant_bridge import QuantBridge

if __name__ == "__main__":
    db = QuantBridge()
    
    # Compress incoming floating point vectors down to 1 byte per dimension integer representations
    db.load_vector(701, [0.23, 0.45, -0.12, 0.78])
    db.load_vector(702, [-0.88, 0.11, 0.54, -0.32])

    target_query = [0.21, 0.49, -0.09, 0.72]
    matched_document = db.query_nearest(target_query)

    print("=== QUANTVECTOR-DB COMPRESSION MIDDLEWARE ===")
    print(f"[*] Closest Quantized Document Match Identified in Byte-Space: ID {matched_document}")
