import ctypes
import os
import sys

class QuantBridge:
    def __init__(self):
        if not os.path.exists("./libquant.so") and not os.path.exists("./libquant.dll"):
            if sys.platform.startswith("win"):
                os.system("gcc -shared -o libquant.dll quant_vector.c")
                lib_path = "./libquant.dll"
            else:
                os.system("gcc -shared -fPIC -o libquant.so quant_vector.c")
                lib_path = "./libquant.so"
        else:
            lib_path = "./libquant.dll" if sys.platform.startswith("win") else "./libquant.so"

        self.lib = ctypes.CDLL(lib_path)
        self.lib.init_quant_store.restype = ctypes.c_void_p
        self.lib.pack_float_vector.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.POINTER(ctypes.c_float)]
        self.lib.scan_nearest_quantized.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_float)]
        self.lib.scan_nearest_quantized.restype = ctypes.c_int
        
        self.store_ptr = self.lib.init_quant_store()

    def load_vector(self, reference_id: int, float_list: list):
        c_array = (ctypes.c_float * len(float_list))(*float_list)
        self.lib.pack_float_vector(self.store_ptr, reference_id, c_array)

    def query_nearest(self, query_float_list: list) -> int:
        c_array = (ctypes.c_float * len(query_float_list))(*query_float_list)
        return self.lib.scan_nearest_quantized(self.store_ptr, c_array)
