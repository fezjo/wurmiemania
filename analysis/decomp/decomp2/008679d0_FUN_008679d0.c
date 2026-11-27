// 008679d0 FUN_008679d0 size=63

void FUN_008679d0(undefined *param_1)

{
  if (DAT_008c33e4 != (code *)0x0) {
    (*DAT_008c33e4)();
    return;
  }
  if ((DAT_008c33e8 == 0) || (*(short *)(DAT_008c33e8 + 0x3a) == 0)) {
    FUN_00809110(param_1);
  }
  else {
    (**(code **)(DAT_008c33e8 + 0x38))(*(undefined4 *)(DAT_008c33e8 + 0x3c),param_1);
  }
  return;
}

