// 008240b8 FUN_008240b8 size=19

void FUN_008240b8(HGDIOBJ param_1)

{
  if ((param_1 != (HGDIOBJ)0x0) && (param_1 != DAT_008c588c)) {
    DeleteObject(param_1);
  }
  return;
}

