// 00825d08 FUN_00825d08 size=86

void FUN_00825d08(int param_1)

{
  if ((*(HDC *)(param_1 + 4) != (HDC)0x0) &&
     (*(byte *)(param_1 + 8) != (~DAT_00825d60 & *(byte *)(param_1 + 8)))) {
    SelectObject(*(HDC *)(param_1 + 4),DAT_008c5898);
    SelectObject(*(HDC *)(param_1 + 4),DAT_008c589c);
    SelectObject(*(HDC *)(param_1 + 4),DAT_008c58a0);
    *(byte *)(param_1 + 8) = ~DAT_00825d60 & *(byte *)(param_1 + 8);
  }
  return;
}

