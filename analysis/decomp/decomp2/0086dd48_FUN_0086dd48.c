// 0086dd48 FUN_0086dd48 size=42

void FUN_0086dd48(int *param_1,char param_2)

{
  bool bVar1;
  
  while( true ) {
    bVar1 = FUN_0086dd40((int)param_1);
    if ((bool)param_2 == bVar1) break;
    if (param_2 == '\0') {
      FUN_0086e210(param_1);
    }
    else {
      FUN_0086e0fc(param_1);
    }
  }
  return;
}

