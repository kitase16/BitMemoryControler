#include <iostream>
#include <cstdint>

#define MinIntBit 8

typedef std::intmax_t int1_t;
typedef std::uintmax_t uint1_t;
typedef std::intmax_t intLN8_t;
typedef std::uintmax_t uintLN8_t;

template<std::size_t CountBit,class T=std::uint8_t,std::size_t SisC=sizeof(T)*MinIntBit>
struct BitMemory {
	T Mems[CountBit / SisC + 0x0f] = { 0, };
	std::size_t Count = CountBit;
};

template<std::size_t N,class T,std::size_t S>
int1_t Index(const BitMemory<N, T, S>& In, std::size_t P) {//seek but not rewritable
	if (In.Count <= P)return -1;
	std::uintmax_t D = P / S;
	std::uintmax_t M = P % S;

	return (In.Mems[D + (M == 0 ? 0 : 1)] & (1 << M))>>M;
}

template<std::size_t N,class T,std::size_t S>
void Raise(BitMemory<N, T, S>& In, std::size_t P) {//set 1point
	if (In.Count <= P)return;
	std::uintmax_t D = P / S;
	std::uintmax_t M = P % S;

	T A = In.Mems[D + (M == 0 ? 0 : 1)] & 1 << M;
	if(!A) In.Mems[D + (M == 0 ? 0 : 1)] |= 1 << M;
}
template<std::size_t N,class T,std::size_t S>
void Drop(BitMemory<N, T, S>& In, std::size_t P) {//set 1point
	if (In.Count <= P)return;
	std::uintmax_t D = P / S;
	std::uintmax_t M = P % S;

	T A = In.Mems[D + (M == 0 ? 0 : 1)] & 1 << M;
	if(A) In.Mems[D + (M == 0 ? 0 : 1)] &= ~(1 << M);
}
template<std::size_t N,class T,std::size_t S>
void Set(BitMemory<N, T, S>& In, std::size_t P, int1_t b) {//set 1point

	if (b) {
		Raise(In, P);
	}
	else {
		Drop(In, P);
	}
}
template<std::size_t N,class T,std::size_t S>
void Toggle(BitMemory<N, T, S>& In, std::size_t P) {//set 1point

	int1_t b = Index(In, P);

	if (!b) {
		Raise(In, P);
	}
	else {
		Drop(In, P);
	}
}
template<std::size_t N,class T,std::size_t S>
int1_t Get(const BitMemory<N, T, S>& In, std::size_t P) {//get
	if (In.Count <= P)return -1;
	std::uintmax_t D = P / S;
	std::uintmax_t M = P % S;

	return (In.Mems[D + (M == 0 ? 0 : 1)] & (1 << M));
}
template<std::size_t N,class T,std::size_t S>
void Print(const BitMemory<N, T, S>& In, std::size_t P,std::size_t Sz) {//get
	
	for (std::size_t i = 0; i < Sz; i++) {
		std::cout << Index(In, P + i);
		if (In.Count <= P + i + 1) { break; }
	}
}
template<std::size_t N,class T,std::size_t S>
void Println(const BitMemory<N, T, S>& In, std::size_t P,std::size_t Sz) {//get
	Print(In, P, Sz);
	std::cout << std::endl;
}
template<class Y,std::size_t TemC=8,std::size_t N,class T,std::size_t S>
Y Capture(const BitMemory<N, T, S>& In, std::size_t P) {// make type by bit sea. after go some chosh.
	if ((In.Count + (sizeof(Y) * TemC)) <= P) return  -1;
	
	Y C = 0;

	for (std::size_t i = 0; i < sizeof(Y) * TemC; i++) {
		C |= Index(In, P + i)<<i;
	}

	return C;
}


template<std::size_t CountBit, class T = std::uint8_t, std::size_t SisC = sizeof(T)* MinIntBit>
struct BitMemoryPointer {
	BitMemory<CountBit, T, SisC>* MemoryP = nullptr_t;
	std::size_t Head = 0;
	std::size_t Len = 0;
};
/** /
template<std::size_t CountBit, class T = std::uint8_t, std::size_t SisC = sizeof(T)* MinIntBit>
struct BitMemoryPointer_Const {
	const BitMemory<CountBit, T, SisC>* MemoryP = nullptr_t;
	const std::size_t Head = 0;
	const std::size_t Len = 0;
};
/**/
template<std::size_t N,class T,std::size_t S>
BitMemoryPointer<N,T,S> GetPointer(const BitMemory<N, T, S>& In, std::size_t P,std::size_t Sz) {//get
	return { &In,P,Sz };
}




template<std::size_t ByteCount=1024>
struct MemoryControler {
	BitMemory<ByteCount*8> Memory;
	std::int16_t Count=0;
	BitMemory<16> Register;
};

int main() {

	MemoryControler MC{};

	Set(MC.Memory, 12, 1);
	Println(MC.Memory, 0, 24);
	Toggle(MC.Memory, 12);
	Println(MC.Memory, 0, 24);	
	Toggle(MC.Memory, 12);
	Println(MC.Memory, 0, 24);	

	auto Y = Capture<std::int16_t>(MC.Memory,6);
	std::cout << Y << std::endl;

}