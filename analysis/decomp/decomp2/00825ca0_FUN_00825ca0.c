// 00825ca0 FUN_00825ca0 size=66

void FUN_00825ca0(int *param_1,int param_2,int param_3,uint param_4)

{
  COLORREF color;
  
  (**(code **)(*param_1 + 0x10))();
  FUN_00825dbc(param_1,DAT_00825ce4);
  color = FUN_00824988(param_4);
  SetPixel((HDC)param_1[1],param_2,param_3,color);
  (**(code **)(*param_1 + 0xc))();
  return;
}

