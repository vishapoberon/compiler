/* voc 5.4.3 [2026/12/02] for gcc LP64 on gentoo xnrtspaSF */

#define SHORTINT INT8
#define INTEGER  INT16
#define LONGINT  INT32
#define SET      UINT32

#include "SYSTEM.h"
#include "Out.h"
#include "Strings.h"


export CHAR VT100_CSI[8];
static CHAR VT100_tmpstr[32];


export void VT100_CHA (INT16 n);
export void VT100_CNL (INT16 n);
export void VT100_CPL (INT16 n);
export void VT100_CUB (INT16 n);
export void VT100_CUD (INT16 n);
export void VT100_CUF (INT16 n);
export void VT100_CUP (INT16 n, INT16 m);
export void VT100_CUU (INT16 n);
export void VT100_DECTCEMh (void);
export void VT100_DECTCEMl (void);
export void VT100_DL (INT16 n);
export void VT100_DSR (INT16 n);
export void VT100_ED (INT16 n);
export void VT100_EL (INT16 n);
static void VT100_EscSeq (INT16 n, CHAR *letter, ADDRESS letter__len);
static void VT100_EscSeq0 (CHAR *letter, ADDRESS letter__len);
static void VT100_EscSeq2 (INT16 n, INT16 m, CHAR *letter, ADDRESS letter__len);
static void VT100_EscSeqSwapped (INT16 n, CHAR *letter, ADDRESS letter__len);
export void VT100_HVP (INT16 n, INT16 m);
export void VT100_IL (INT16 n);
export void VT100_IntToStr (INT32 int_, CHAR *str, ADDRESS str__len);
export void VT100_RCP (void);
export void VT100_Reset (void);
static void VT100_Reverse0 (CHAR *str, ADDRESS str__len, INT16 start, INT16 end);
export void VT100_SCP (void);
export void VT100_SD (INT16 n);
export void VT100_SGR (INT16 n);
export void VT100_SGR2 (INT16 n, INT16 m);
export void VT100_SU (INT16 n);
export void VT100_SetAttr (CHAR *attr, ADDRESS attr__len);


static void VT100_Reverse0 (CHAR *str, ADDRESS str__len, INT16 start, INT16 end)
{
	CHAR h;
	while (start < end) {
		h = str[__X_AT(start, str__len, (CHAR*)"../../src/runtime/VT100.Mod", 28, (CHAR*)"VT100", 6, 82, 17, 2217)];
		str[__X_AT(start, str__len, (CHAR*)"../../src/runtime/VT100.Mod", 28, (CHAR*)"VT100", 6, 82, 29, 2229)] = str[__X_AT(end, str__len, (CHAR*)"../../src/runtime/VT100.Mod", 28, (CHAR*)"VT100", 6, 82, 43, 2243)];
		str[__X_AT(end, str__len, (CHAR*)"../../src/runtime/VT100.Mod", 28, (CHAR*)"VT100", 6, 82, 53, 2253)] = h;
		start += 1;
		end -= 1;
	}
}

void VT100_IntToStr (INT32 int_, CHAR *str, ADDRESS str__len)
{
	CHAR b[21];
	INT16 s, e;
	if (str__len == 0) {
		return;
	}
	if (int_ == (-2147483647-1)) {
		__MOVE("-2147483648", b, 12);
		e = 11;
	} else {
		if (int_ < 0) {
			b[0] = '-';
			int_ = -int_;
			s = 1;
		} else {
			s = 0;
		}
		e = s;
		do {
			b[__X_AT(e, 21, (CHAR*)"../../src/runtime/VT100.Mod", 28, (CHAR*)"VT100", 6, 112, 12, 3128)] = __CHR((int)__MOD(int_, 10) + 48);
			int_ = __DIV(int_, 10);
			e += 1;
		} while (!(int_ == 0));
		b[__X_AT(e, 21, (CHAR*)"../../src/runtime/VT100.Mod", 28, (CHAR*)"VT100", 6, 116, 10, 3235)] = 0x00;
		VT100_Reverse0((void*)b, 21, s, e - 1);
	}
	__COPY(b, str, str__len);
}

static void VT100_EscSeq0 (CHAR *letter, ADDRESS letter__len)
{
	CHAR cmd[32];
	__DUP(letter, letter__len, CHAR);
	__COPY(VT100_CSI, cmd, 32);
	Strings_Append(letter, letter__len, (void*)cmd, 32);
	Out_String(cmd, 32);
	__DEL(letter);
}

static void VT100_EscSeq (INT16 n, CHAR *letter, ADDRESS letter__len)
{
	CHAR nstr[16];
	CHAR cmd[40];
	__DUP(letter, letter__len, CHAR);
	VT100_IntToStr(n, (void*)nstr, 16);
	__COPY(VT100_CSI, cmd, 40);
	Strings_Append(nstr, 16, (void*)cmd, 40);
	Strings_Append(letter, letter__len, (void*)cmd, 40);
	Out_String(cmd, 40);
	__DEL(letter);
}

static void VT100_EscSeqSwapped (INT16 n, CHAR *letter, ADDRESS letter__len)
{
	CHAR nstr[16];
	CHAR cmd[40];
	__DUP(letter, letter__len, CHAR);
	VT100_IntToStr(n, (void*)nstr, 16);
	__COPY(VT100_CSI, cmd, 40);
	Strings_Append(letter, letter__len, (void*)cmd, 40);
	Strings_Append(nstr, 16, (void*)cmd, 40);
	Out_String(cmd, 40);
	__DEL(letter);
}

static void VT100_EscSeq2 (INT16 n, INT16 m, CHAR *letter, ADDRESS letter__len)
{
	CHAR nstr[16], mstr[16];
	CHAR cmd[48];
	__DUP(letter, letter__len, CHAR);
	VT100_IntToStr(n, (void*)nstr, 16);
	VT100_IntToStr(m, (void*)mstr, 16);
	__COPY(VT100_CSI, cmd, 48);
	Strings_Append(nstr, 16, (void*)cmd, 48);
	Strings_Append((CHAR*)";", 2, (void*)cmd, 48);
	Strings_Append(mstr, 16, (void*)cmd, 48);
	Strings_Append(letter, letter__len, (void*)cmd, 48);
	Out_String(cmd, 48);
	__DEL(letter);
}

void VT100_Reset (void)
{
	CHAR cmd[8];
	__COPY("\033", cmd, 8);
	Strings_Append((CHAR*)"c", 2, (void*)cmd, 8);
	Out_String(cmd, 8);
	Out_Ln();
}

void VT100_CUU (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"A", 2);
}

void VT100_CUD (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"B", 2);
}

void VT100_CUF (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"C", 2);
}

void VT100_CUB (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"D", 2);
}

void VT100_CNL (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"E", 2);
}

void VT100_CPL (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"F", 2);
}

void VT100_CHA (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"G", 2);
}

void VT100_CUP (INT16 n, INT16 m)
{
	VT100_EscSeq2(n, m, (CHAR*)"H", 2);
}

void VT100_ED (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"J", 2);
}

void VT100_EL (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"K", 2);
}

void VT100_SU (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"S", 2);
}

void VT100_SD (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"T", 2);
}

void VT100_HVP (INT16 n, INT16 m)
{
	VT100_EscSeq2(n, m, (CHAR*)"f", 2);
}

void VT100_SGR (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"m", 2);
}

void VT100_SGR2 (INT16 n, INT16 m)
{
	VT100_EscSeq2(n, m, (CHAR*)"m", 2);
}

void VT100_IL (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"L", 2);
}

void VT100_DL (INT16 n)
{
	VT100_EscSeq(n, (CHAR*)"M", 2);
}

void VT100_DSR (INT16 n)
{
	VT100_EscSeq(6, (CHAR*)"n", 2);
}

void VT100_SCP (void)
{
	VT100_EscSeq0((CHAR*)"s", 2);
}

void VT100_RCP (void)
{
	VT100_EscSeq0((CHAR*)"u", 2);
}

void VT100_DECTCEMl (void)
{
	VT100_EscSeq0((CHAR*)"\?25l", 5);
}

void VT100_DECTCEMh (void)
{
	VT100_EscSeq0((CHAR*)"\?25h", 5);
}

void VT100_SetAttr (CHAR *attr, ADDRESS attr__len)
{
	CHAR tmpstr[32];
	__DUP(attr, attr__len, CHAR);
	__COPY(VT100_CSI, tmpstr, 32);
	Strings_Append(attr, attr__len, (void*)tmpstr, 32);
	Out_String(tmpstr, 32);
	__DEL(attr);
}


export void *VT100__init(void)
{
	__DEFMOD;
	__MODULE_IMPORT(Out);
	__MODULE_IMPORT(Strings);
	__REGMOD("VT100", 0);
	__REGCMD("DECTCEMh", VT100_DECTCEMh);
	__REGCMD("DECTCEMl", VT100_DECTCEMl);
	__REGCMD("RCP", VT100_RCP);
	__REGCMD("Reset", VT100_Reset);
	__REGCMD("SCP", VT100_SCP);
/* BEGIN */
	__COPY("\033", VT100_CSI, 8);
	Strings_Append((CHAR*)"[", 2, (void*)VT100_CSI, 8);
	__ENDMOD;
}
