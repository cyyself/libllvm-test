#include <llvm-c/Disassembler.h>
#include <llvm-c/Target.h>
#include <cstdio>
#include <cstdint>

static void init_llvm(void)
{
	static bool init;

	if (!init) {
		LLVMInitializeAllTargetInfos();
		LLVMInitializeAllTargetMCs();
		LLVMInitializeAllDisassemblers();
		init = true;
	}
}

struct symbol_lookup_storage {
	uint64_t branch_addr;
	uint64_t pcrel_load_addr;
};

const char *symbol_lookup_callback(void *DisInfo,
                                   uint64_t ReferenceValue,
                                   uint64_t *ReferenceType,
                                   uint64_t ReferencePC,
                                   const char **ReferenceName) {
    symbol_lookup_storage *storage = static_cast<symbol_lookup_storage *>(DisInfo);
    static const char *msg = "test";
    fprintf(stderr, "symbol_lookup_callback called:\n");
    fprintf(stderr, "  ReferenceValue: 0x%lx\n", ReferenceValue);
    fprintf(stderr, "  ReferenceType: %lu\n", *ReferenceType);
    fprintf(stderr, "  ReferencePC: 0x%lx\n", ReferencePC);
    *ReferenceType = LLVMDisassembler_ReferenceType_InOut_None;
    return nullptr;
}

int main() {
    init_llvm();
    symbol_lookup_storage storage;
    LLVMDisasmContextRef dc = LLVMCreateDisasm(
        "x86_64-linux-gnu",
        &storage,
        0,
        NULL,
        symbol_lookup_callback);
    
    unsigned char buffer[16] = {0x75u, 0xefu, 0x0}; // jne -0xf
    char disasm_out[256];
    // disasm_out[0] = 0;

    int len = LLVMDisasmInstruction(
        dc,
        buffer,
        sizeof(buffer),
        0x1145,
        disasm_out,
        255);
    
    printf("Disassembled instruction: %s\n", disasm_out);

    LLVMDisasmDispose(dc);
    return 0;
}