<?php

namespace Rector\Tests\DowngradePhp80\Rector\FuncCall\DowngradeArrayFilterNullableCallbackRector\Fixture;

final class SkipFirstClassCallable
{
    public function run()
    {
        $callback = array_filter(...);
    }
}
