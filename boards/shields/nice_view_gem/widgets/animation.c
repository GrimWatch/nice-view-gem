#include <stdlib.h>
#include <zephyr/kernel.h>
#include "animation.h"

LV_IMG_DECLARE(crystal_01);
LV_IMG_DECLARE(crystal_02);
LV_IMG_DECLARE(crystal_03);
LV_IMG_DECLARE(crystal_04);
LV_IMG_DECLARE(crystal_05);
LV_IMG_DECLARE(crystal_06);
LV_IMG_DECLARE(crystal_07);
LV_IMG_DECLARE(crystal_08);
LV_IMG_DECLARE(crystal_09);
LV_IMG_DECLARE(crystal_10);
LV_IMG_DECLARE(crystal_11);
LV_IMG_DECLARE(crystal_12);
LV_IMG_DECLARE(crystal_13);
LV_IMG_DECLARE(crystal_14);
LV_IMG_DECLARE(crystal_15);
LV_IMG_DECLARE(crystal_16);

const lv_img_dsc_t *anim_imgs[] = {
    &crystal_01, &crystal_02, &crystal_03, &crystal_04, &crystal_05, &crystal_06,
    &crystal_07, &crystal_08, &crystal_09, &crystal_10, &crystal_11, &crystal_12,
    &crystal_13, &crystal_14, &crystal_15, &crystal_16,
};

bool nice_view_anim_enabled = true;
lv_obj_t *nice_view_anim_obj = NULL;

void nice_view_toggle_animation() {
    nice_view_anim_enabled = !nice_view_anim_enabled;
    zmk_display_reset(); 
}

void draw_animation(lv_obj_t *canvas) {
    if (nice_view_anim_obj != NULL) {
        lv_obj_del(nice_view_anim_obj);
        nice_view_anim_obj = NULL;
    }

    lv_obj_t *art = NULL;

    if (nice_view_anim_enabled) {
        lv_obj_t *art = lv_animimg_create(canvas);
        nice_view_anim_obj = art;

        lv_obj_center(art);

        lv_animimg_set_src(art, (const void **)anim_imgs, 16);
        lv_animimg_set_duration(art, CONFIG_NICE_VIEW_GEM_ANIMATION_MS);
        lv_animimg_set_repeat_count(art, LV_ANIM_REPEAT_INFINITE);
        lv_animimg_start(art);
    }
    else {
        lv_obj_t *art = lv_img_create(canvas);
        nice_view_anim_obj = art;

        int length = sizeof(anim_imgs) / sizeof(anim_imgs[0]);
        srand(k_uptime_get_32());
        int random_index = rand() % length;

        lv_img_set_src(art, anim_imgs[random_index]);
    }

    lv_obj_align(art, LV_ALIGN_TOP_LEFT, 36, 0);
}