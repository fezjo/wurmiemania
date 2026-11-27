// 0086849c FUN_0086849c size=65

void FUN_0086849c(int *param_1)

{
  int iVar1;
  byte *local_10c;
  undefined1 local_108;
  byte local_104 [256];
  
  FUN_00803ad4(*param_1,local_104);
  local_10c = local_104;
  local_108 = 4;
  iVar1 = FUN_0080c3e8((int)PTR_DAT_00816608,'\x01',(byte *)"%s, read type error",0,&local_10c);
  FUN_00804350(iVar1);
  return;
}

