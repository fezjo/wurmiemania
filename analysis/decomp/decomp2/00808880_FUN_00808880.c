// 00808880 FUN_00808880 size=53

void FUN_00808880(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_0080273c(0xc);
  *puVar1 = DAT_008c2164;
  puVar1[1] = *(undefined4 *)PTR_DAT_008c3b70;
  puVar1[2] = param_1;
  DAT_008c2164 = puVar1;
  *(undefined1 **)PTR_DAT_008c3b70 = &LAB_00808854;
  return;
}

