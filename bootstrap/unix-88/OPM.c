/* voc 5.4.3 [2026/12/02] for gcc LP64 on gentoo xnrtspaSF */

#define SHORTINT INT8
#define INTEGER  INT16
#define LONGINT  INT32
#define SET      UINT32

#include "SYSTEM.h"
#include "Configuration.h"
#include "Files.h"
#include "Modules.h"
#include "Out.h"
#include "Platform.h"
#include "Reals.h"
#include "Strings.h"
#include "Texts.h"
#include "VT100.h"

typedef
	void (*OPM_ArgumentReader)(INT16, CHAR*, ADDRESS );

typedef
	CHAR OPM_FileName[128];

typedef
	struct {
		ADDRESS len[1];
		INT32 data[1];
	} *OPM_LineStarts;


static CHAR OPM_currentComment[1024];
static BOOLEAN OPM_hasComment;
export CHAR OPM_SourceFileName[256];
static OPM_LineStarts OPM_sourceLines;
static INT32 OPM_sourceLineCount;
static CHAR OPM_GlobalModel[10];
export CHAR OPM_Model[10];
static INT16 OPM_GlobalAddressSize;
export INT16 OPM_AddressSize;
static INT16 OPM_GlobalAlignment;
export INT16 OPM_Alignment;
export UINT32 OPM_GlobalOptions, OPM_Options;
export INT16 OPM_ShortintSize, OPM_IntegerSize, OPM_LongintSize, OPM_SetSize;
export INT64 OPM_MaxIndex;
export LONGREAL OPM_MinReal, OPM_MaxReal, OPM_MinLReal, OPM_MaxLReal;
export BOOLEAN OPM_noerr;
export INT32 OPM_curpos, OPM_errpos, OPM_breakpc;
export INT16 OPM_currFile, OPM_level, OPM_pc, OPM_entno;
export CHAR OPM_modName[64];
export CHAR OPM_objname[64];
static INT32 OPM_lasterrpos;
static Texts_Reader OPM_inR;
static Texts_Text OPM_Log, OPM_Errors;
static Files_Rider OPM_oldSF, OPM_newSF;
static Files_Rider OPM_R[3];
static Files_File OPM_oldSFile, OPM_newSFile, OPM_HFile, OPM_BFile, OPM_HIFile;
static INT16 OPM_S, OPM_argumentCount;
static OPM_ArgumentReader OPM_argumentReader;
export CHAR OPM_InstallDir[1024];
export CHAR OPM_LibraryDir[1024];
static CHAR OPM_BaseLibraryDir[1024];
export CHAR OPM_ResourceDir[1024];
export CHAR OPM_SharedImports[64][64];
export INT16 OPM_SharedImportCount;


static void OPM_Append (Files_Rider *R, ADDRESS *R__typ, Files_File F);
export void OPM_CloseFiles (void);
export void OPM_CloseOldSym (void);
export INT16 OPM_CountArguments (void);
export void OPM_DeleteObj (CHAR *modulename, ADDRESS modulename__len);
export void OPM_DeleteSym (CHAR *modulename, ADDRESS modulename__len);
export void OPM_FPrint (INT32 *fp, INT64 val);
export void OPM_FPrintLReal (INT32 *fp, LONGREAL val);
export void OPM_FPrintReal (INT32 *fp, REAL val);
export void OPM_FPrintSet (INT32 *fp, UINT64 val);
static void OPM_FindInstallDir (void);
static void OPM_FindLibraryDir (BOOLEAN local);
static void OPM_FingerprintBytes (INT32 *fp, SYSTEM_BYTE *bytes, ADDRESS bytes__len);
export void OPM_Get (CHAR *ch);
static void OPM_GetArgument (INT16 n, CHAR *value, ADDRESS value__len);
export void OPM_GetComment (CHAR *text, ADDRESS text__len);
export void OPM_Init (BOOLEAN *done);
export void OPM_InitOptions (void);
export INT16 OPM_Integer (INT64 n);
static BOOLEAN OPM_IsProbablyInstallDir (CHAR *s, ADDRESS s__len);
export void OPM_LogCompiling (CHAR *modname, ADDRESS modname__len);
static void OPM_LogErrMsg (INT16 n);
export void OPM_LogVT100 (CHAR *vt100code, ADDRESS vt100code__len);
export void OPM_LogW (CHAR ch);
export void OPM_LogWLn (void);
export void OPM_LogWNum (INT64 i, INT64 len);
export void OPM_LogWStr (CHAR *s, ADDRESS s__len);
export INT32 OPM_Longint (INT64 n);
static void OPM_MakeFileName (CHAR *name, ADDRESS name__len, CHAR *FName, ADDRESS FName__len, CHAR *ext, ADDRESS ext__len);
export void OPM_Mark (INT16 n, INT32 pos);
export void OPM_NewSym (CHAR *modName, ADDRESS modName__len);
export void OPM_OldSym (CHAR *modName, ADDRESS modName__len, BOOLEAN *done);
export void OPM_OpenFiles (CHAR *moduleName, ADDRESS moduleName__len);
export BOOLEAN OPM_OpenPar (void);
export void OPM_RegisterNewSym (void);
static void OPM_ScanOptions (CHAR *s, ADDRESS s__len);
export void OPM_SetArguments (INT16 count, OPM_ArgumentReader reader);
static void OPM_SetMaxReals (void);
static void OPM_ShowLine (INT32 pos);
export INT64 OPM_SignedMaximum (INT32 bytecount);
export INT64 OPM_SignedMinimum (INT32 bytecount);
export void OPM_SourceLocation (INT32 pos, INT32 *line, INT32 *column);
export void OPM_StoreComment (CHAR *text, ADDRESS text__len);
export void OPM_SymRCh (CHAR *ch);
export INT32 OPM_SymRInt (void);
export INT64 OPM_SymRInt64 (void);
export void OPM_SymRLReal (LONGREAL *lr);
export void OPM_SymRReal (REAL *r);
export void OPM_SymRSet (UINT64 *s);
export void OPM_SymWCh (CHAR ch);
export void OPM_SymWInt (INT64 i);
export void OPM_SymWLReal (LONGREAL lr);
export void OPM_SymWReal (REAL r);
export void OPM_SymWSet (UINT64 s);
export void OPM_Write (CHAR ch);
static void OPM_WriteExactReal (LONGREAL r);
export void OPM_WriteHex (INT64 i);
export void OPM_WriteInt (INT64 i);
export void OPM_WriteLn (void);
export void OPM_WriteReal (LONGREAL r, CHAR suffx);
export void OPM_WriteString (CHAR *s, ADDRESS s__len);
export void OPM_WriteStringVar (CHAR *s, ADDRESS s__len);
export BOOLEAN OPM_eofSF (void);
export void OPM_err (INT16 n);

#define OPM_GetAlignment(a)	struct {char c; long long l;} _s; *a = (char*)&_s.l - (char*)&_s

void OPM_LogW (CHAR ch)
{
	Out_Char(ch);
}

void OPM_LogWStr (CHAR *s, ADDRESS s__len)
{
	__DUP(s, s__len, CHAR);
	Out_String(s, s__len);
	__DEL(s);
}

void OPM_LogWNum (INT64 i, INT64 len)
{
	Out_Int(i, len);
}

void OPM_LogWLn (void)
{
	Out_Ln();
}

void OPM_LogVT100 (CHAR *vt100code, ADDRESS vt100code__len)
{
	__DUP(vt100code, vt100code__len, CHAR);
	if ((Out_IsConsole && !__IN(16, OPM_Options, 32))) {
		VT100_SetAttr(vt100code, vt100code__len);
	}
	__DEL(vt100code);
}

void OPM_LogCompiling (CHAR *modname, ADDRESS modname__len)
{
	__DUP(modname, modname__len, CHAR);
	OPM_LogWStr((CHAR*)"Compiling ", 11);
	OPM_LogWStr(modname, modname__len);
	if (__IN(18, OPM_Options, 32)) {
		OPM_LogWStr((CHAR*)", s:", 5);
		OPM_LogWNum(__ASHL(OPM_ShortintSize, 3), 1);
		OPM_LogWStr((CHAR*)" i:", 4);
		OPM_LogWNum(__ASHL(OPM_IntegerSize, 3), 1);
		OPM_LogWStr((CHAR*)" l:", 4);
		OPM_LogWNum(__ASHL(OPM_LongintSize, 3), 1);
		OPM_LogWStr((CHAR*)" adr:", 6);
		OPM_LogWNum(__ASHL(OPM_AddressSize, 3), 1);
		OPM_LogWStr((CHAR*)" algn:", 7);
		OPM_LogWNum(__ASHL(OPM_Alignment, 3), 1);
	}
	OPM_LogW('.');
	__DEL(modname);
}

void OPM_StoreComment (CHAR *text, ADDRESS text__len)
{
	INT16 i;
	__DUP(text, text__len, CHAR);
	i = 0;
	while ((i < 1023 && text[__X_AT(i, text__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 177, 43, 6057)] != 0x00)) {
		OPM_currentComment[__X_AT(i, 1024, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 178, 22, 6090)] = text[__X_AT(i, text__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 178, 33, 6101)];
		i += 1;
	}
	OPM_currentComment[__X_AT(i, 1024, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 180, 20, 6140)] = 0x00;
	OPM_hasComment = 1;
	__DEL(text);
}

void OPM_GetComment (CHAR *text, ADDRESS text__len)
{
	INT16 i;
	if (OPM_hasComment) {
		i = 0;
		while ((((i < text__len && i < 1024)) && OPM_currentComment[__X_AT(i, 1024, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 189, 69, 6376)] != 0x00)) {
			text[__X_AT(i, text__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 190, 14, 6401)] = OPM_currentComment[__X_AT(i, 1024, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 190, 35, 6422)];
			i += 1;
		}
		text[__X_AT(i, text__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 192, 12, 6455)] = 0x00;
		OPM_hasComment = 0;
	} else {
		text[0] = 0x00;
	}
}

INT64 OPM_SignedMaximum (INT32 bytecount)
{
	INT64 result;
	result = 1;
	result = __LSH(result, __ASHL(bytecount, 3) - 2, 64);
	return result + (result - 1);
}

INT64 OPM_SignedMinimum (INT32 bytecount)
{
	return -OPM_SignedMaximum(bytecount) - 1;
}

INT32 OPM_Longint (INT64 n)
{
	INT32 r;
	if (!Platform_LittleEndian) {
		__GET((ADDRESS)&n + 4, r, INT32);
	} else {
		__GET((ADDRESS)&n, r, INT32);
	}
	return r;
}

INT16 OPM_Integer (INT64 n)
{
	INT16 r;
	if (!Platform_LittleEndian) {
		__GET((ADDRESS)&n + 6, r, INT16);
	} else {
		__GET((ADDRESS)&n, r, INT16);
	}
	return r;
}

void OPM_SetArguments (INT16 count, OPM_ArgumentReader reader)
{
	OPM_argumentCount = count;
	OPM_argumentReader = reader;
}

INT16 OPM_CountArguments (void)
{
	if (OPM_argumentReader == NIL) {
		return Modules_ArgCount;
	}
	return OPM_argumentCount;
}

static void OPM_GetArgument (INT16 n, CHAR *value, ADDRESS value__len)
{
	value[0] = 0x00;
	if (OPM_argumentReader == NIL) {
		Modules_GetArg(n, (void*)value, value__len);
	} else {
		((OPM_ArgumentReader)__NIL_AT((ADDRESS)(OPM_argumentReader), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 261, 10, 8271))(n, (void*)value, value__len);
	}
}

static void OPM_ScanOptions (CHAR *s, ADDRESS s__len)
{
	INT16 i;
	__DUP(s, s__len, CHAR);
	i = 1;
	while (s[__X_AT(i, s__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 269, 13, 8430)] != 0x00) {
		switch (s[__X_AT(i, s__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 270, 14, 8454)]) {
			case 'n': 
				OPM_Options = OPM_Options ^ 0x02;
				break;
			case 'p': 
				OPM_Options = OPM_Options ^ 0x20;
				break;
			case 'a': 
				OPM_Options = OPM_Options ^ 0x80;
				break;
			case 'r': 
				OPM_Options = OPM_Options ^ 0x04;
				break;
			case 't': 
				OPM_Options = OPM_Options ^ 0x08;
				break;
			case 'x': 
				OPM_Options = OPM_Options ^ 0x01;
				break;
			case 'e': 
				OPM_Options = OPM_Options ^ 0x0200;
				break;
			case 's': 
				OPM_Options = OPM_Options ^ 0x10;
				break;
			case 'F': 
				OPM_Options = OPM_Options ^ 0x020000;
				break;
			case 'm': 
				OPM_Options = OPM_Options ^ 0x0400;
				break;
			case 'M': 
				OPM_Options = OPM_Options ^ 0x8000;
				break;
			case 'S': 
				OPM_Options = OPM_Options ^ 0x2000;
				break;
			case 'c': 
				OPM_Options = OPM_Options ^ 0x4000;
				break;
			case 'l': 
				OPM_Options = OPM_Options ^ 0x080000;
				break;
			case 'L': 
				OPM_Options = OPM_Options ^ 0x100000;
				break;
			case 'd': 
				OPM_Options = OPM_Options ^ 0x200000;
				break;
			case 'D': 
				OPM_Options = OPM_Options ^ 0x400000;
				break;
			case 'j': 
				OPM_Options = OPM_Options ^ 0x800000;
				break;
			case 'P': 
				OPM_Options = OPM_Options ^ 0x01000000;
				break;
			case 'G': 
				OPM_Options = OPM_Options ^ 0x02000000;
				break;
			case 'f': 
				OPM_Options = OPM_Options ^ 0x010000;
				break;
			case 'V': 
				OPM_Options = OPM_Options ^ 0x040000;
				break;
			case 'O': 
				if (i + 1 >= Strings_Length(s, s__len)) {
					OPM_LogWStr((CHAR*)"-O option requires following size model character.", 51);
					OPM_LogWLn();
				} else {
					OPM_Model[0] = s[__X_AT(i + 1, s__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 304, 30, 10625)];
					OPM_Model[1] = 0x00;
					if ((((OPM_Model[0] != '2' && OPM_Model[0] != 'C')) && OPM_Model[0] != 'V')) {
						OPM_LogWStr((CHAR*)"Unrecognised size model character following -O.", 48);
						OPM_LogWLn();
					}
					i += 1;
				}
				break;
			case 'A': 
				if (i + 2 >= Strings_Length(s, s__len)) {
					OPM_LogWStr((CHAR*)"-M option requires two following digits.", 41);
					OPM_LogWLn();
				} else {
					OPM_AddressSize = (INT16)s[__X_AT(i + 1, s__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 313, 37, 11070)] - 48;
					OPM_Alignment = (INT16)s[__X_AT(i + 2, s__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 313, 74, 11107)] - 48;
					i += 2;
				}
				break;
			default: 
				OPM_LogWStr((CHAR*)"  warning: option ", 19);
				OPM_LogW('-');
				OPM_LogW(s[__X_AT(i, s__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 319, 16, 11258)]);
				OPM_LogWStr((CHAR*)" ignored", 9);
				OPM_LogWLn();
				break;
		}
		i += 1;
	}
	__DEL(s);
}

BOOLEAN OPM_OpenPar (void)
{
	CHAR s[256];
	OPM_noerr = 1;
	if (OPM_CountArguments() <= 1) {
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Oberon-2 compiler v", 20);
		OPM_LogWStr(Configuration_versionLong, 76);
		OPM_LogW('.');
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Based on Ofront by J. Templ and Software Templ OEG.", 52);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Further development by Norayr Chilingarian, David Brown and others.", 68);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Loaded from ", 13);
		OPM_LogWStr(Modules_BinaryDir, 1024);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Usage:", 7);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"  ", 3);
		OPM_LogWStr((CHAR*)"voc", 4);
		OPM_LogWStr((CHAR*)" options {files {options}}.", 28);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Options:", 9);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"  Run time safety", 18);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -n   Halt on NIL pointer dereference. On by default.", 57);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -p   Initialise pointers to NIL. On by default.", 52);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -a   Halt on assertion failures. On by default.", 52);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -r   Halt on range check failures.", 39);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -t   Halt on type guard failure. On by default.", 52);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -x   Halt on index out of range. On by default.", 52);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"  Symbol file management", 25);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -e   Allow extension of old symbol file.", 45);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -s   Allow generation of new symbol file.", 46);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -F   Force generation of new symbol file.", 46);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"  C compiler and linker control", 32);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -m   This module is main. Link dynamically.", 48);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -M   This module is main. Link statically.", 47);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -S   Don't call C compiler", 31);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -c   Don't link.", 21);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -l   Build a loadable module library (ELF, minimal runtime supplied by host).", 82);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -mL  Main program using the shared minimal runtime and module libraries.", 77);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -md  Application module and dlopen host; shared minimal core and dynamic libc.", 83);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -mD  Application module and dlopen host; embedded minimal core and dynamic libc.", 85);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -d   Shorthand for -md.", 28);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -M cannot be combined with -L/-d/-D; static system linking is not a module-host mode.", 90);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"  Experimental Oberon-V", 24);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -j   Enable experimental Oberon-V ALL statements (sequential C).", 69);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -jP  Generate OpenMP CPU-parallel ALL statements.", 54);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -jG  Generate OpenMP GPU-offloading ALL statements.", 56);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -P/-G require -j and are mutually exclusive.", 49);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"  Miscellaneous", 16);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -f   Disable VT100 control characters in status output.", 60);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -V   Display compiler debugging messages.", 46);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"  Size model for elementary types (default O2)", 47);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -O2   Original Oberon / Oberon-2:  8 bit SHORTINT, 16 bit INTEGER, 32 bit LONGINT and SET.", 95);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -OC   Component Pascal:           16 bit SHORTINT, 32 bit INTEGER and SET, 64 bit LONGINT.", 95);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -OV   Alternate large model:       8 bit SHORTINT, 32 bit INTEGER, 64 bit LONGINT and SET.", 95);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"  Target machine address size and alignment (default is that of the running compiler binary)", 93);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -A44   32 bit addresses, 32 bit alignment (e.g. Unix/linux 32 bit on x86).", 79);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -A48   32 bit addresses, 64 bit alignment (e.g. Windows 32 bit on x86, linux 32 bit on arm).", 97);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"    -A88   64 bit addresses, 64 bit alignment (e.g. 64 bit platforms).", 71);
		OPM_LogWLn();
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"All options are off by default, except where noted above.", 58);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Initial options specify defaults for all files.", 48);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Options following a filename are specific to that file.", 56);
		OPM_LogWLn();
		OPM_LogWStr((CHAR*)"Repeating an option toggles its value.", 39);
		OPM_LogWLn();
		return 0;
	} else {
		OPM_AddressSize = 8;
		OPM_GetAlignment(&OPM_Alignment);
		__MOVE("2", OPM_Model, 2);
		OPM_Options = 0xab;
		OPM_S = 1;
		OPM_GetArgument(OPM_S, (void*)s, 256);
		while (s[0] == '-') {
			OPM_ScanOptions(s, 256);
			OPM_S += 1;
			OPM_GetArgument(OPM_S, (void*)s, 256);
		}
		OPM_GlobalAddressSize = OPM_AddressSize;
		OPM_GlobalAlignment = OPM_Alignment;
		__MOVE(OPM_Model, OPM_GlobalModel, 10);
		OPM_GlobalOptions = OPM_Options;
		return 1;
	}
	__RETCHK;
}

void OPM_InitOptions (void)
{
	CHAR s[256];
	CHAR searchpath[1024], modules[1024];
	CHAR MODULES[1024];
	OPM_Options = OPM_GlobalOptions;
	__MOVE(OPM_GlobalModel, OPM_Model, 10);
	OPM_Alignment = OPM_GlobalAlignment;
	OPM_AddressSize = OPM_GlobalAddressSize;
	OPM_GetArgument(OPM_S, (void*)s, 256);
	while (s[0] == '-') {
		OPM_ScanOptions(s, 256);
		OPM_S += 1;
		OPM_GetArgument(OPM_S, (void*)s, 256);
	}
	if (((__IN(24, OPM_Options, 32) || __IN(25, OPM_Options, 32)) && !__IN(23, OPM_Options, 32))) {
		OPM_LogWStr((CHAR*)"-P/-G require -j.", 18);
		OPM_LogWLn();
		OPM_noerr = 0;
		return;
	}
	if ((__IN(24, OPM_Options, 32) && __IN(25, OPM_Options, 32))) {
		OPM_LogWStr((CHAR*)"-P and -G are mutually exclusive.", 34);
		OPM_LogWLn();
		OPM_noerr = 0;
		return;
	}
	if (__IN(15, OPM_Options, 32)) {
		OPM_Options |= __SETOF(10,32);
	}
	if ((__IN(15, OPM_Options, 32) && (__IN(21, OPM_Options, 32) || __IN(22, OPM_Options, 32)))) {
		OPM_LogWStr((CHAR*)"-M cannot be combined with -d/-D: loading hosts require dynamic libc; use -md or -mD.", 86);
		OPM_LogWLn();
		OPM_noerr = 0;
		return;
	}
	if ((__IN(15, OPM_Options, 32) && __IN(20, OPM_Options, 32))) {
		OPM_LogWStr((CHAR*)"-ML is not supported: -M means static linking; use -mL or an embedded-core loading host (-mD).", 95);
		OPM_LogWLn();
		OPM_noerr = 0;
		return;
	}
	if (__IN(22, OPM_Options, 32)) {
		if (!__IN(10, OPM_Options, 32)) {
			OPM_LogWStr((CHAR*)"-D requires -m; use -mD for an embedded-core loading host.", 59);
			OPM_LogWLn();
			OPM_noerr = 0;
			return;
		}
		OPM_Options |= __SETOF(21,32);
	}
	if ((__IN(19, OPM_Options, 32) && (__IN(10, OPM_Options, 32) || __IN(21, OPM_Options, 32)))) {
		OPM_LogWStr((CHAR*)"-l cannot be combined with -m/-M/-d/-D; use -l for a module or -md/-mD for a loading host.", 91);
		OPM_LogWLn();
		OPM_noerr = 0;
		return;
	}
	if (__IN(21, OPM_Options, 32)) {
		OPM_Options &= ~__SETOF(10,32);
		OPM_Options |= __SETOF(19,32);
	}
	if (__IN(19, OPM_Options, 32)) {
		OPM_Options |= __SETOF(20,32);
	}
	if ((((__IN(20, OPM_Options, 32) && !__IN(10, OPM_Options, 32))) && !__IN(19, OPM_Options, 32))) {
		OPM_LogWStr((CHAR*)"-L requires -m, -l or -d.", 26);
		OPM_LogWLn();
		OPM_noerr = 0;
		return;
	}
	OPM_SharedImportCount = 0;
	OPM_MaxIndex = OPM_SignedMaximum(OPM_AddressSize);
	switch (OPM_Model[0]) {
		case '2': 
			OPM_ShortintSize = 1;
			OPM_IntegerSize = 2;
			OPM_LongintSize = 4;
			OPM_SetSize = 4;
			break;
		case 'C': 
			OPM_ShortintSize = 2;
			OPM_IntegerSize = 4;
			OPM_LongintSize = 8;
			OPM_SetSize = 4;
			break;
		case 'V': 
			OPM_ShortintSize = 1;
			OPM_IntegerSize = 4;
			OPM_LongintSize = 8;
			OPM_SetSize = 8;
			break;
		default: 
			OPM_ShortintSize = 1;
			OPM_IntegerSize = 2;
			OPM_LongintSize = 4;
			OPM_SetSize = 4;
			break;
	}
	__MOVE(OPM_InstallDir, OPM_ResourceDir, 1024);
	__MOVE(OPM_BaseLibraryDir, OPM_LibraryDir, 1024);
	if (__IN(20, OPM_Options, 32)) {
		Strings_Append((CHAR*)"/modular", 9, (void*)OPM_ResourceDir, 1024);
		Platform_GetEnv((CHAR*)"VOCLIBDIR", 10, (void*)MODULES, 1024);
		if (MODULES[0] == 0x00) {
			Strings_Append((CHAR*)"/voc/modular/", 14, (void*)OPM_LibraryDir, 1024);
			Strings_Append(OPM_Model, 10, (void*)OPM_LibraryDir, 1024);
		}
	}
	if (OPM_ResourceDir[0] != 0x00) {
		Strings_Append((CHAR*)"/", 2, (void*)OPM_ResourceDir, 1024);
		Strings_Append(OPM_Model, 10, (void*)OPM_ResourceDir, 1024);
	}
	modules[0] = 0x00;
	Platform_GetEnv((CHAR*)"MODULES", 8, (void*)modules, 1024);
	__MOVE(".", searchpath, 2);
	Platform_GetEnv((CHAR*)"OBERON", 7, (void*)searchpath, 1024);
	Strings_Append((CHAR*)";.;", 4, (void*)searchpath, 1024);
	Strings_Append(modules, 1024, (void*)searchpath, 1024);
	Strings_Append((CHAR*)";", 2, (void*)searchpath, 1024);
	Strings_Append(OPM_ResourceDir, 1024, (void*)searchpath, 1024);
	Strings_Append((CHAR*)"/sym;", 6, (void*)searchpath, 1024);
	Files_SetSearchPath(searchpath, 1024);
}

void OPM_Init (BOOLEAN *done)
{
	Texts_Text T = NIL;
	INT32 beg, end, time;
	CHAR s[256];
	*done = 0;
	OPM_curpos = 0;
	OPM_sourceLines = __NEWARR(NIL, 4, 4, 1, 1, ((INT64)(256)));
	(((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 512, 39, 22563))->data)[0] = 0;
	OPM_sourceLineCount = 1;
	if (OPM_S >= OPM_CountArguments()) {
		return;
	}
	OPM_GetArgument(OPM_S, (void*)s, 256);
	__NEW(T, Texts_TextDesc);
	Texts_Open(T, s, 256);
	OPM_LogWStr(s, 256);
	OPM_LogWStr((CHAR*)"  ", 3);
	__COPY(s, OPM_SourceFileName, 256);
	if (((Texts_Text)__NIL_AT((ADDRESS)(T), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 521, 9, 22811))->len == 0) {
		OPM_LogWLn();
		OPM_LogWStr(s, 256);
		OPM_LogWStr((CHAR*)": error: source file is empty or cannot be opened", 50);
		OPM_LogWLn();
	} else {
		Texts_OpenReader(&OPM_inR, Texts_Reader__typ, T, 0);
		*done = 1;
	}
	OPM_S += 1;
	OPM_level = 0;
	OPM_noerr = *done;
	OPM_errpos = OPM_curpos;
	OPM_lasterrpos = OPM_curpos - 10;
}

void OPM_Get (CHAR *ch)
{
	OPM_LineStarts lines = NIL;
	INT32 i, _for__15;
	OPM_curpos = Texts_Pos(&OPM_inR, Texts_Reader__typ);
	Texts_Read(&OPM_inR, Texts_Reader__typ, &*ch);
	if (*ch == 0x0d || *ch == 0x0a) {
		if (OPM_sourceLineCount == ((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 543, 43, 23441))->len[0]) {
			lines = __NEWARR(NIL, 4, 4, 1, 1, ((ADDRESS)((__ASHL(((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 544, 35, 23483))->len[0], 1)))));
			_for__15 = OPM_sourceLineCount - 1;
			i = 0;
			while (i <= _for__15) {
				(((OPM_LineStarts)__NIL_AT((ADDRESS)(lines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 545, 49, 23540))->data)[__X_AT(i, ((OPM_LineStarts)__NIL_AT((ADDRESS)(lines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 545, 49, 23540))->len[0], (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 545, 50, 23541)] = (((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 545, 67, 23558))->data)[__X_AT(i, ((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 545, 67, 23558))->len[0], (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 545, 68, 23559)];
				i += 1;
			}
			OPM_sourceLines = lines;
		}
		(((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 549, 18, 23690))->data)[__X_AT(OPM_sourceLineCount, ((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 549, 18, 23690))->len[0], (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 549, 19, 23691)] = Texts_Pos(&OPM_inR, Texts_Reader__typ);
		OPM_sourceLineCount += 1;
	}
	if ((*ch < 0x09 && !OPM_inR.eot)) {
		*ch = ' ';
	}
}

void OPM_SourceLocation (INT32 pos, INT32 *line, INT32 *column)
{
	INT32 low, high, middle;
	if (OPM_sourceLines == NIL || OPM_sourceLineCount == 0) {
		*line = 1;
		*column = pos + 1;
		return;
	}
	low = 0;
	high = OPM_sourceLineCount;
	while (low + 1 < high) {
		middle = low + __ASHR(high - low, 1);
		if ((((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 562, 21, 24160))->data)[__X_AT(middle, ((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 562, 21, 24160))->len[0], (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 562, 22, 24161)] <= pos) {
			low = middle;
		} else {
			high = middle;
		}
	}
	*line = low + 1;
	*column = (pos - (((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 564, 49, 24276))->data)[__X_AT(low, ((OPM_LineStarts)__NIL_AT((ADDRESS)(OPM_sourceLines), (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 564, 49, 24276))->len[0], (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 564, 50, 24277)]) + 1;
}

static void OPM_MakeFileName (CHAR *name, ADDRESS name__len, CHAR *FName, ADDRESS FName__len, CHAR *ext, ADDRESS ext__len)
{
	INT16 i, j;
	CHAR ch;
	__DUP(ext, ext__len, CHAR);
	i = 0;
	for (;;) {
		ch = name[__X_AT(i, name__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 571, 21, 24457)];
		if (ch == 0x00) {
			break;
		}
		FName[__X_AT(i, FName__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 573, 13, 24506)] = ch;
		i += 1;
	}
	j = 0;
	do {
		ch = ext[__X_AT(j, ext__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 576, 22, 24566)];
		FName[__X_AT(i, FName__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 576, 32, 24576)] = ch;
		i += 1;
		j += 1;
	} while (!(ch == 0x00));
	__DEL(ext);
}

static void OPM_LogErrMsg (INT16 n)
{
	INT16 l;
	Texts_Scanner S;
	CHAR c;
	if (n < 0) {
		n = -n;
	}
	if (OPM_Errors == NIL) {
		__NEW(OPM_Errors, Texts_TextDesc);
		Texts_Open(OPM_Errors, (CHAR*)"Errors.Txt", 11);
	}
	Texts_OpenScanner(&S, Texts_Scanner__typ, OPM_Errors, 0);
	do {
		l = S.line;
		Texts_Scan(&S, Texts_Scanner__typ);
	} while (!((((l != S.line && S.class == 3)) && S.i == n) || S.eot));
	if (!S.eot) {
		Texts_Read((void*)&S, Texts_Scanner__typ, &c);
		while (c == ' ' || c == 0x09) {
			Texts_Read((void*)&S, Texts_Scanner__typ, &c);
		}
		while ((!S.eot && c >= ' ')) {
			Out_Char(c);
			Texts_Read((void*)&S, Texts_Scanner__typ, &c);
		}
	}
}

static void OPM_ShowLine (INT32 pos)
{
	Files_File f = NIL;
	Files_Rider r;
	CHAR line[1023];
	INT32 i, lineNumber, column, digits, number, length;
	CHAR ch;
	f = Files_Old(OPM_SourceFileName, 256);
	if (f == NIL) {
		return;
	}
	OPM_SourceLocation(pos, &lineNumber, &column);
	Files_Set(&r, Files_Rider__typ, f, (pos - column) + 1);
	i = 0;
	Files_Read(&r, Files_Rider__typ, (void*)&ch);
	while ((((((ch != 0x00 && ch != 0x0d)) && ch != 0x0a)) && i < 1022)) {
		line[__X_AT(i, 1023, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 613, 12, 25647)] = ch;
		i += 1;
		Files_Read(&r, Files_Rider__typ, (void*)&ch);
	}
	line[__X_AT(i, 1023, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 615, 10, 25701)] = 0x00;
	length = i;
	OPM_LogWNum(lineNumber, 4);
	OPM_LogWStr((CHAR*)": ", 3);
	OPM_LogWStr(line, 1023);
	OPM_LogWLn();
	digits = 1;
	number = lineNumber;
	while (number >= 10) {
		digits += 1;
		number = __DIV(number, 10);
	}
	if (digits < 4) {
		digits = 4;
	}
	i = digits + 2;
	while (i > 0) {
		OPM_LogW(' ');
		i -= 1;
	}
	i = 0;
	while ((i < column - 1 && i < length)) {
		if (line[__X_AT(i, 1023, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 625, 15, 26072)] == 0x09) {
			OPM_LogW(0x09);
		} else {
			OPM_LogW(' ');
		}
		i += 1;
	}
	OPM_LogVT100((CHAR*)"32m", 4);
	OPM_LogW('^');
	OPM_LogVT100((CHAR*)"0m", 3);
}

void OPM_Mark (INT16 n, INT32 pos)
{
	INT32 line, column;
	if (pos == -1) {
		pos = 0;
	}
	if (n >= 0) {
		OPM_noerr = 0;
		if ((pos >= OPM_lasterrpos && pos <= OPM_lasterrpos + 9)) {
			return;
		}
		OPM_lasterrpos = pos;
	}
	OPM_LogWLn();
	OPM_LogWLn();
	if (pos >= 0) {
		OPM_SourceLocation(pos, &line, &column);
		OPM_LogWStr(OPM_SourceFileName, 256);
		OPM_LogW(':');
		OPM_LogWNum(line, 1);
		OPM_LogW(':');
		OPM_LogWNum(column, 1);
		OPM_LogWStr((CHAR*)": ", 3);
	}
	if (n >= 0) {
		OPM_LogVT100((CHAR*)"31m", 4);
		OPM_LogWStr((CHAR*)"error: ", 8);
	} else {
		OPM_LogVT100((CHAR*)"35m", 4);
		OPM_LogWStr((CHAR*)"warning: ", 10);
	}
	OPM_LogVT100((CHAR*)"0m", 3);
	if (n < 249) {
		OPM_LogErrMsg(n);
	} else if (n == 255) {
		OPM_LogWStr((CHAR*)"pc ", 4);
		OPM_LogWNum(OPM_breakpc, 1);
	} else if (n == 254) {
		OPM_LogWStr((CHAR*)"pc not found", 13);
	} else {
		OPM_LogWStr(OPM_objname, 64);
		if (n == 253) {
			OPM_LogWStr((CHAR*)" is new, compile with option e", 31);
		} else if (n == 252) {
			OPM_LogWStr((CHAR*)" is redefined, compile with option s", 37);
		} else if (n == 251) {
			OPM_LogWStr((CHAR*)" is redefined (private part only), compile with option s", 57);
		} else if (n == 250) {
			OPM_LogWStr((CHAR*)" is no longer visible, compile with option s", 45);
		} else if (n == 249) {
			OPM_LogWStr((CHAR*)" is not consistently imported, recompile imports", 49);
		}
	}
	if (n >= 0) {
		OPM_LogWStr((CHAR*)" [err ", 7);
	} else {
		OPM_LogWStr((CHAR*)" [warning ", 11);
	}
	OPM_LogWNum(__ABS(n), 1);
	if (pos >= 0) {
		OPM_LogWStr((CHAR*)" at pos ", 9);
		OPM_LogWNum(pos, 1);
	}
	OPM_LogW(']');
	OPM_LogWLn();
	if (pos >= 0) {
		OPM_ShowLine(pos);
		OPM_LogWLn();
	}
}

void OPM_err (INT16 n)
{
	OPM_Mark(n, OPM_errpos);
}

static void OPM_FingerprintBytes (INT32 *fp, SYSTEM_BYTE *bytes, ADDRESS bytes__len)
{
	INT16 i;
	INT32 l;
	__ASSERT(__MASK(bytes__len, -4) == 0, 0);
	i = 0;
	while (i < bytes__len) {
		__GET((ADDRESS)&bytes[__X_AT(i, bytes__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 681, 35, 28032)], l, INT32);
		*fp = __ROTL((INT32)((UINT32)*fp ^ (UINT32)l), 1, 32);
		i += 4;
	}
}

void OPM_FPrint (INT32 *fp, INT64 val)
{
	OPM_FingerprintBytes(&*fp, (void*)&val, 8);
}

void OPM_FPrintSet (INT32 *fp, UINT64 val)
{
	OPM_FingerprintBytes(&*fp, (void*)&val, 8);
}

void OPM_FPrintReal (INT32 *fp, REAL val)
{
	OPM_FingerprintBytes(&*fp, (void*)&val, 4);
}

void OPM_FPrintLReal (INT32 *fp, LONGREAL val)
{
	OPM_FingerprintBytes(&*fp, (void*)&val, 8);
}

void OPM_SymRCh (CHAR *ch)
{
	Files_Read(&OPM_oldSF, Files_Rider__typ, (void*)&*ch);
}

INT32 OPM_SymRInt (void)
{
	INT32 k;
	Files_ReadNum(&OPM_oldSF, Files_Rider__typ, (void*)&k, 4);
	return k;
}

INT64 OPM_SymRInt64 (void)
{
	INT64 k;
	Files_ReadNum(&OPM_oldSF, Files_Rider__typ, (void*)&k, 8);
	return k;
}

void OPM_SymRSet (UINT64 *s)
{
	Files_ReadNum(&OPM_oldSF, Files_Rider__typ, (void*)&*s, 8);
}

void OPM_SymRReal (REAL *r)
{
	Files_ReadReal(&OPM_oldSF, Files_Rider__typ, &*r);
}

void OPM_SymRLReal (LONGREAL *lr)
{
	Files_ReadLReal(&OPM_oldSF, Files_Rider__typ, &*lr);
}

void OPM_CloseOldSym (void)
{
	Files_Close(Files_Base(&OPM_oldSF, Files_Rider__typ));
}

void OPM_OldSym (CHAR *modName, ADDRESS modName__len, BOOLEAN *done)
{
	CHAR tag, ver;
	OPM_FileName fileName;
	INT16 res;
	OPM_oldSFile = NIL;
	*done = 0;
	OPM_MakeFileName((void*)modName, modName__len, (void*)fileName, 128, (CHAR*)".sym", 5);
	OPM_oldSFile = Files_Old(fileName, 128);
	*done = OPM_oldSFile != NIL;
	if (*done) {
		Files_Set(&OPM_oldSF, Files_Rider__typ, OPM_oldSFile, 0);
		Files_Read(&OPM_oldSF, Files_Rider__typ, (void*)&tag);
		Files_Read(&OPM_oldSF, Files_Rider__typ, (void*)&ver);
		if (tag != 0xf7 || ver != 0x84) {
			if (!__IN(4, OPM_Options, 32)) {
				OPM_err(-306);
			}
			OPM_CloseOldSym();
			*done = 0;
		}
	}
}

BOOLEAN OPM_eofSF (void)
{
	return OPM_oldSF.eof;
}

void OPM_SymWCh (CHAR ch)
{
	Files_Write(&OPM_newSF, Files_Rider__typ, ch);
}

void OPM_SymWInt (INT64 i)
{
	Files_WriteNum(&OPM_newSF, Files_Rider__typ, i);
}

void OPM_SymWSet (UINT64 s)
{
	Files_WriteNum(&OPM_newSF, Files_Rider__typ, (INT64)s);
}

void OPM_SymWReal (REAL r)
{
	Files_WriteReal(&OPM_newSF, Files_Rider__typ, r);
}

void OPM_SymWLReal (LONGREAL lr)
{
	Files_WriteLReal(&OPM_newSF, Files_Rider__typ, lr);
}

void OPM_RegisterNewSym (void)
{
	if (__STRCMP(OPM_modName, "SYSTEM") != 0 || __IN(10, OPM_Options, 32)) {
		Files_Register(OPM_newSFile);
	}
}

void OPM_DeleteSym (CHAR *modulename, ADDRESS modulename__len)
{
	OPM_FileName fn;
	INT16 res;
	OPM_MakeFileName((void*)modulename, modulename__len, (void*)fn, 128, (CHAR*)".sym", 5);
	Files_Delete(fn, 128, &res);
}

void OPM_DeleteObj (CHAR *modulename, ADDRESS modulename__len)
{
	OPM_FileName fn;
	INT16 res;
	OPM_MakeFileName((void*)modulename, modulename__len, (void*)fn, 128, (CHAR*)".o", 3);
	Files_Delete(fn, 128, &res);
}

void OPM_NewSym (CHAR *modName, ADDRESS modName__len)
{
	OPM_FileName fileName;
	OPM_MakeFileName((void*)modName, modName__len, (void*)fileName, 128, (CHAR*)".sym", 5);
	OPM_newSFile = Files_New(fileName, 128);
	if (OPM_newSFile != NIL) {
		Files_Set(&OPM_newSF, Files_Rider__typ, OPM_newSFile, 0);
		Files_Write(&OPM_newSF, Files_Rider__typ, 0xf7);
		Files_Write(&OPM_newSF, Files_Rider__typ, 0x84);
	} else {
		OPM_err(153);
	}
}

void OPM_Write (CHAR ch)
{
	Files_Write(&OPM_R[__X_AT(OPM_currFile, 3, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 805, 23, 31695)], Files_Rider__typ, ch);
}

void OPM_WriteString (CHAR *s, ADDRESS s__len)
{
	INT16 i;
	i = 0;
	while (s[__X_AT(i, s__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 811, 13, 31820)] != 0x00) {
		i += 1;
	}
	Files_WriteBytes(&OPM_R[__X_AT(OPM_currFile, 3, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 812, 24, 31867)], Files_Rider__typ, (void*)s, s__len * 1, i);
}

void OPM_WriteStringVar (CHAR *s, ADDRESS s__len)
{
	INT16 i;
	i = 0;
	while (s[__X_AT(i, s__len, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 818, 13, 32003)] != 0x00) {
		i += 1;
	}
	Files_WriteBytes(&OPM_R[__X_AT(OPM_currFile, 3, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 819, 24, 32050)], Files_Rider__typ, (void*)s, s__len * 1, i);
}

void OPM_WriteHex (INT64 i)
{
	CHAR s[3];
	INT32 digit;
	digit = __ASHR(__SHORT(i, 2147483648LL), 4);
	if (digit < 10) {
		s[0] = __CHR(48 + digit);
	} else {
		s[0] = __CHR(87 + digit);
	}
	digit = __MASK(__SHORT(i, 2147483648LL), -16);
	if (digit < 10) {
		s[1] = __CHR(48 + digit);
	} else {
		s[1] = __CHR(87 + digit);
	}
	s[2] = 0x00;
	OPM_WriteString(s, 3);
}

void OPM_WriteInt (INT64 i)
{
	CHAR s[26];
	INT64 i1, k;
	if ((i == OPM_SignedMinimum(2) || i == OPM_SignedMinimum(4)) || i == OPM_SignedMinimum(8)) {
		OPM_Write('(');
		OPM_WriteInt(i + 1);
		OPM_WriteString((CHAR*)"-1)", 4);
	} else {
		i1 = __ABS(i);
		if (i1 <= 2147483647) {
			k = 0;
		} else {
			__MOVE("LL", s, 3);
			k = 2;
		}
		s[__X_AT(k, 26, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 845, 9, 33203)] = __CHR(__MOD(i1, 10) + 48);
		i1 = __DIV(i1, 10);
		k += 1;
		while (i1 > 0) {
			s[__X_AT(k, 26, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 846, 25, 33285)] = __CHR(__MOD(i1, 10) + 48);
			i1 = __DIV(i1, 10);
			k += 1;
		}
		if (i < 0) {
			s[__X_AT(k, 26, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 847, 23, 33370)] = '-';
			k += 1;
		}
		while (k > 0) {
			k -= 1;
			OPM_Write(s[__X_AT(k, 26, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 848, 39, 33432)]);
		}
	}
}

static void OPM_WriteExactReal (LONGREAL r)
{
	CHAR s[40];
	Reals_FormatLongReal(r, (void*)s, 40);
	OPM_WriteStringVar((void*)s, 40);
}

void OPM_WriteReal (LONGREAL r, CHAR suffx)
{
	Texts_Writer W;
	Texts_Text T = NIL;
	Texts_Reader R;
	CHAR s[32];
	CHAR ch;
	INT16 i;
	if (__MASK(__ASHR(__VAL(INT64, r), 52), -2048) != 2047) {
		if (suffx == 'f') {
			OPM_WriteString((CHAR*)"(REAL)", 7);
		} else {
			OPM_WriteString((CHAR*)"(LONGREAL)", 11);
		}
		OPM_WriteExactReal(r);
	} else {
		Texts_OpenWriter(&W, Texts_Writer__typ);
		if (suffx == 'f') {
			Texts_WriteLongReal(&W, Texts_Writer__typ, r, 16);
		} else {
			Texts_WriteLongReal(&W, Texts_Writer__typ, r, 23);
		}
		__NEW(T, Texts_TextDesc);
		Texts_Open(T, (CHAR*)"", 1);
		Texts_Append(T, W.buf);
		Texts_OpenReader(&R, Texts_Reader__typ, T, 0);
		i = 0;
		Texts_Read(&R, Texts_Reader__typ, &ch);
		while (ch != 0x00) {
			s[__X_AT(i, 32, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 870, 26, 34263)] = ch;
			i += 1;
			Texts_Read(&R, Texts_Reader__typ, &ch);
		}
		s[__X_AT(i, 32, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 873, 9, 34380)] = 0x00;
		i = 0;
		ch = s[0];
		while ((ch != 'D' && ch != 0x00)) {
			i += 1;
			ch = s[__X_AT(i, 32, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 875, 55, 34470)];
		}
		if (ch == 'D') {
			s[__X_AT(i, 32, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 876, 26, 34504)] = 'e';
		}
		OPM_WriteString(s, 32);
	}
}

void OPM_WriteLn (void)
{
	Files_Write(&OPM_R[__X_AT(OPM_currFile, 3, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 882, 23, 34614)], Files_Rider__typ, 0x0a);
}

static void OPM_Append (Files_Rider *R, ADDRESS *R__typ, Files_File F)
{
	Files_Rider R1;
	CHAR buffer[4096];
	if (F != NIL) {
		Files_Set(&R1, Files_Rider__typ, F, 0);
		Files_ReadBytes(&R1, Files_Rider__typ, (void*)buffer, 4096, 4096);
		while (4096 - R1.res > 0) {
			Files_WriteBytes(&*R, R__typ, (void*)buffer, 4096, 4096 - R1.res);
			Files_ReadBytes(&R1, Files_Rider__typ, (void*)buffer, 4096, 4096);
		}
	}
}

void OPM_OpenFiles (CHAR *moduleName, ADDRESS moduleName__len)
{
	OPM_FileName FName;
	__COPY(moduleName, OPM_modName, 64);
	OPM_HFile = Files_New((CHAR*)"", 1);
	if (OPM_HFile != NIL) {
		Files_Set(&OPM_R[0], Files_Rider__typ, OPM_HFile, 0);
	} else {
		OPM_err(153);
	}
	OPM_MakeFileName((void*)moduleName, moduleName__len, (void*)FName, 128, (CHAR*)".c", 3);
	OPM_BFile = Files_New(FName, 128);
	if (OPM_BFile != NIL) {
		Files_Set(&OPM_R[1], Files_Rider__typ, OPM_BFile, 0);
	} else {
		OPM_err(153);
	}
	OPM_MakeFileName((void*)moduleName, moduleName__len, (void*)FName, 128, (CHAR*)".h", 3);
	OPM_HIFile = Files_New(FName, 128);
	if (OPM_HIFile != NIL) {
		Files_Set(&OPM_R[2], Files_Rider__typ, OPM_HIFile, 0);
	} else {
		OPM_err(153);
	}
}

void OPM_CloseFiles (void)
{
	OPM_FileName FName;
	INT16 res;
	if (OPM_noerr) {
		OPM_LogWStr((CHAR*)"  ", 3);
		OPM_LogWNum(Files_Pos(&OPM_R[1], Files_Rider__typ), 0);
		OPM_LogWStr((CHAR*)" chars.", 8);
	}
	if (OPM_noerr) {
		if (__STRCMP(OPM_modName, "SYSTEM") == 0) {
			if (!__IN(10, OPM_Options, 32)) {
				Files_Register(OPM_BFile);
			}
		} else if (!__IN(10, OPM_Options, 32)) {
			OPM_Append(&OPM_R[2], Files_Rider__typ, OPM_HFile);
			Files_Register(OPM_HIFile);
			Files_Register(OPM_BFile);
		} else {
			OPM_MakeFileName((void*)OPM_modName, 64, (void*)FName, 128, (CHAR*)".h", 3);
			Files_Delete(FName, 128, &res);
			OPM_MakeFileName((void*)OPM_modName, 64, (void*)FName, 128, (CHAR*)".sym", 5);
			Files_Delete(FName, 128, &res);
			Files_Register(OPM_BFile);
		}
	}
	OPM_HFile = NIL;
	OPM_BFile = NIL;
	OPM_HIFile = NIL;
	OPM_newSFile = NIL;
	OPM_oldSFile = NIL;
	Files_Set(&OPM_R[0], Files_Rider__typ, NIL, 0);
	Files_Set(&OPM_R[1], Files_Rider__typ, NIL, 0);
	Files_Set(&OPM_R[2], Files_Rider__typ, NIL, 0);
	Files_Set(&OPM_newSF, Files_Rider__typ, NIL, 0);
	Files_Set(&OPM_oldSF, Files_Rider__typ, NIL, 0);
}

static BOOLEAN OPM_IsProbablyInstallDir (CHAR *s, ADDRESS s__len)
{
	CHAR testpath[4096];
	Platform_FileIdentity identity;
	__DUP(s, s__len, CHAR);
	__COPY(s, testpath, 4096);
	Strings_Append((CHAR*)"/lib/lib", 9, (void*)testpath, 4096);
	Strings_Append((CHAR*)"voc", 4, (void*)testpath, 4096);
	Strings_Append((CHAR*)"-O2", 4, (void*)testpath, 4096);
	Strings_Append((CHAR*)".a", 3, (void*)testpath, 4096);
	if (Platform_IdentifyByName(testpath, 4096, &identity, Platform_FileIdentity__typ) != 0) {
		__DEL(s);
		return 0;
	}
	__COPY(s, testpath, 4096);
	Strings_Append((CHAR*)"/2/include/Oberon.h", 20, (void*)testpath, 4096);
	if (Platform_IdentifyByName(testpath, 4096, &identity, Platform_FileIdentity__typ) != 0) {
		__DEL(s);
		return 0;
	}
	__COPY(s, testpath, 4096);
	Strings_Append((CHAR*)"/2/sym/Files.sym", 17, (void*)testpath, 4096);
	if (Platform_IdentifyByName(testpath, 4096, &identity, Platform_FileIdentity__typ) != 0) {
		__DEL(s);
		return 0;
	}
	__DEL(s);
	return 1;
}

static void OPM_FindLibraryDir (BOOLEAN local)
{
	CHAR env[1024];
	if (local) {
		__COPY(OPM_InstallDir, OPM_LibraryDir, 1024);
		Strings_Append((CHAR*)"/lib", 5, (void*)OPM_LibraryDir, 1024);
	} else {
		__COPY("/usr/local/lib", OPM_LibraryDir, 1024);
	}
	Platform_GetEnv((CHAR*)"VOCLIBDIR", 10, (void*)env, 1024);
	if (env[0] != 0x00) {
		__COPY(env, OPM_LibraryDir, 1024);
	}
}

static void OPM_FindInstallDir (void)
{
	INT16 i;
	CHAR env[1024];
	Platform_GetEnv((CHAR*)"VOCROOT", 8, (void*)env, 1024);
	if (env[0] != 0x00) {
		__COPY(env, OPM_InstallDir, 1024);
		OPM_FindLibraryDir(OPM_IsProbablyInstallDir(OPM_InstallDir, 1024));
		return;
	}
	__COPY(Modules_BinaryDir, OPM_InstallDir, 1024);
	Strings_Append((CHAR*)"/", 2, (void*)OPM_InstallDir, 1024);
	Strings_Append((CHAR*)"voc", 4, (void*)OPM_InstallDir, 1024);
	Strings_Append((CHAR*)".d", 3, (void*)OPM_InstallDir, 1024);
	if (OPM_IsProbablyInstallDir(OPM_InstallDir, 1024)) {
		OPM_FindLibraryDir(1);
		return;
	}
	__COPY(Modules_BinaryDir, OPM_InstallDir, 1024);
	i = Strings_Length(OPM_InstallDir, 1024);
	while ((i > 0 && OPM_InstallDir[__X_AT(i - 1, 1024, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 992, 33, 38517)] != '/')) {
		i -= 1;
	}
	if ((i > 0 && OPM_InstallDir[__X_AT(i - 1, 1024, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 993, 30, 38573)] == '/')) {
		OPM_InstallDir[__X_AT(i - 1, 1024, (CHAR*)"../../src/compiler/OPM.Mod", 27, (CHAR*)"OPM", 4, 994, 18, 38607)] = 0x00;
		if (OPM_IsProbablyInstallDir(OPM_InstallDir, 1024)) {
			OPM_FindLibraryDir(1);
			return;
		}
	}
	__COPY("", OPM_InstallDir, 1024);
	OPM_FindLibraryDir(0);
}

static void OPM_SetMaxReals (void)
{
	INT32 i32;
	INT64 i64;
	REAL r;
	i32 = 2139095039;
	r = __VAL(REAL, i32);
	OPM_MaxReal = r;
	i64 = 9218868437227405311LL;
	OPM_MaxLReal = __VAL(LONGREAL, i64);
}

static void EnumPtrs(void (*P)(void*))
{
	P(OPM_sourceLines);
	__ENUMR(&OPM_inR, Texts_Reader__typ, 72, 1, P);
	P(OPM_Log);
	P(OPM_Errors);
	__ENUMR(&OPM_oldSF, Files_Rider__typ, 24, 1, P);
	__ENUMR(&OPM_newSF, Files_Rider__typ, 24, 1, P);
	__ENUMR(OPM_R, Files_Rider__typ, 24, 3, P);
	P(OPM_oldSFile);
	P(OPM_newSFile);
	P(OPM_HFile);
	P(OPM_BFile);
	P(OPM_HIFile);
}


export void *OPM__init(void)
{
	__DEFMOD;
	__MODULE_IMPORT(Configuration);
	__MODULE_IMPORT(Files);
	__MODULE_IMPORT(Modules);
	__MODULE_IMPORT(Out);
	__MODULE_IMPORT(Platform);
	__MODULE_IMPORT(Reals);
	__MODULE_IMPORT(Strings);
	__MODULE_IMPORT(Texts);
	__MODULE_IMPORT(VT100);
	__REGMOD("OPM", EnumPtrs);
	__REGCMD("CloseFiles", OPM_CloseFiles);
	__REGCMD("CloseOldSym", OPM_CloseOldSym);
	__REGCMD("InitOptions", OPM_InitOptions);
	__REGCMD("LogWLn", OPM_LogWLn);
	__REGCMD("RegisterNewSym", OPM_RegisterNewSym);
	__REGCMD("WriteLn", OPM_WriteLn);
/* BEGIN */
	OPM_SetMaxReals();
	OPM_MinReal = -OPM_MaxReal;
	OPM_MinLReal = -OPM_MaxLReal;
	OPM_FindInstallDir();
	__COPY(OPM_LibraryDir, OPM_BaseLibraryDir, 1024);
	OPM_hasComment = 0;
	OPM_currentComment[0] = 0x00;
	__ENDMOD;
}
