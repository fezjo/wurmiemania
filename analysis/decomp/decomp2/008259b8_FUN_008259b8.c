// 008259b8 FUN_008259b8 size=55

void FUN_008259b8(int *param_1,RECT *param_2)

{
  HBRUSH hbr;
  
  (**(code **)(*param_1 + 0x10))();
  FUN_00825dbc(param_1,DAT_008259f0);
  hbr = (HBRUSH)FUN_00825648(param_1[5]);
  FillRect((HDC)param_1[1],param_2,hbr);
  (**(code **)(*param_1 + 0xc))();
  return;
}

