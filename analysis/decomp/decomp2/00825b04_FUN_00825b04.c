// 00825b04 FUN_00825b04 size=61

void FUN_00825b04(int *param_1,undefined *param_2,LPSIZE param_3)

{
  int c;
  LPCSTR lpString;
  
  FUN_00825dbc(param_1,DAT_00825b44);
  param_3->cx = 0;
  param_3->cy = 0;
  c = FUN_00804bf4((int)param_2);
  lpString = FUN_00804df4(param_2);
  GetTextExtentPoint32A((HDC)param_1[1],lpString,c,param_3);
  return;
}

