// 008140f8 FUN_008140f8 size=19

undefined4 FUN_008140f8(char param_1,char param_2)

{
  undefined3 in_register_00000001;
  undefined4 uVar1;
  
  if (param_1 == '\x01') {
    if (param_2 != '\x01') {
      return 0;
    }
    uVar1 = CONCAT31(in_register_00000001,1);
  }
  else {
    uVar1 = CONCAT31(in_register_00000001,2);
  }
  return uVar1;
}

