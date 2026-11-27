// 00806178 FUN_00806178 size=31

void FUN_00806178(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_0080273c(8);
  *puVar1 = DAT_008c2040;
  puVar1[1] = param_1;
  DAT_008c2040 = puVar1;
  return;
}

