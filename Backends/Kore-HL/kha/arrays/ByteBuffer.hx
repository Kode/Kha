package kha.arrays;

abstract ByteBuffer(Pointer) from Pointer to Pointer {
	function new(bytearray: Pointer) {
		this = bytearray;
	}

	public static function create(length: Int): ByteBuffer {
		return new ByteBuffer(kinc_bytebuffer_alloc(length));
	}

	@:hlNative("std", "kinc_bytebuffer_alloc") static function kinc_bytebuffer_alloc(elements: Int): Pointer {
		return null;
	}
}
