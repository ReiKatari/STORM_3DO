package com.storm3do.emulator.ui.common

import androidx.compose.foundation.Image
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.layout.ContentScale
import androidx.compose.ui.res.painterResource
import androidx.compose.ui.unit.Dp
import androidx.compose.ui.unit.dp
import com.storm3do.emulator.R

@Composable
fun WatermelonMark(
    modifier: Modifier = Modifier,
    height: Dp = 26.dp,
) {
    Image(
        painter = painterResource(id = R.drawable.storm_3do_logo),
        contentDescription = "STORM 3DO",
        contentScale = ContentScale.Crop,
        modifier = modifier
            .size(height)
            .clip(RoundedCornerShape(height * 0.22f)),
    )
}
