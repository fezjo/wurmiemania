// 00804064 FUN_00804064 size=266

undefined4 FUN_00804064(void)

{
  int iVar1;
  ULONG_PTR UVar2;
  LONG LVar3;
  PEXCEPTION_RECORD pEVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  PVOID pvVar7;
  int unaff_ESI;
  undefined4 *in_FS_OFFSET;
  _EXCEPTION_POINTERS _Stack00000004;
  undefined4 uStackY_34;
  PCONTEXT pCStackY_30;
  undefined4 uStackY_2c;
  undefined4 uStackY_24;
  PVOID pvStackY_20;
  ULONG_PTR UStackY_1c;
  undefined4 uStackY_14;
  
  if (((_Stack00000004.ExceptionRecord)->ExceptionFlags & 6) != 0) {
    return 1;
  }
  UVar2 = (_Stack00000004.ExceptionRecord)->ExceptionInformation[1];
  pvVar7 = (PVOID)(_Stack00000004.ExceptionRecord)->ExceptionInformation[0];
  pEVar4 = _Stack00000004.ExceptionRecord;
  if ((_Stack00000004.ExceptionRecord)->ExceptionCode != 0xeedfade) {
    FUN_00803ab0();
    if (DAT_008c5010 == (code *)0x0) {
      return 1;
    }
    UVar2 = (*DAT_008c5010)();
    if (UVar2 == 0) {
      return 1;
    }
    if ((((_Stack00000004.ExceptionRecord)->ExceptionCode != 0xeefface) &&
        (UVar2 = FUN_00803f7c(UVar2), DAT_008c2030 != 0)) && (DAT_008c202c == '\0')) {
      LVar3 = UnhandledExceptionFilter(&_Stack00000004);
      if (LVar3 == 0) {
        return 1;
      }
      pvVar7 = (_Stack00000004.ExceptionRecord)->ExceptionAddress;
      pEVar4 = _Stack00000004.ExceptionRecord;
      goto LAB_00804118;
    }
    pvVar7 = (_Stack00000004.ExceptionRecord)->ExceptionAddress;
    pEVar4 = _Stack00000004.ExceptionRecord;
  }
  if ((1 < DAT_008c2030) && (DAT_008c202c == '\0')) {
    uStackY_14 = 0x804110;
    LVar3 = UnhandledExceptionFilter(&_Stack00000004);
    if (LVar3 == 0) {
      return 1;
    }
  }
LAB_00804118:
  pEVar4->ExceptionFlags = pEVar4->ExceptionFlags | 2;
  uStackY_14 = *in_FS_OFFSET;
  uStackY_24 = 0;
  uStackY_2c = 0x80413c;
  pCStackY_30 = _Stack00000004.ContextRecord;
  uStackY_34 = 0x80413c;
  pvStackY_20 = pvVar7;
  UStackY_1c = UVar2;
  (*DAT_008c5018)();
  uStackY_34 = 0x804145;
  puVar5 = FUN_00806a04();
  uStackY_34 = *puVar5;
  *puVar5 = &uStackY_34;
  iVar1 = *(int *)(unaff_ESI + 4);
  *(undefined1 **)(unaff_ESI + 4) = &LAB_00804168;
  FUN_00803fcc();
                    /* WARNING: Could not recover jumptable at 0x00804166. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar6 = (*(code *)(iVar1 + 5))();
  return uVar6;
}

