// 00837efc FUN_00837efc size=59

bool FUN_00837efc(uint param_1)

{
  LRESULT LVar1;
  bool bVar2;
  
  bVar2 = false;
  if (*(int *)(DAT_008c5b5c + 4) != 0) {
    LVar1 = FUN_00837dc8(*(HWND *)(DAT_008c5b5c + 8),param_1,DAT_008c5b5c,
                         (undefined4 *)(DAT_008c5b5c + 0xc),*(int *)(DAT_008c5b5c + 4));
    bVar2 = LVar1 != 0;
  }
  return bVar2;
}

