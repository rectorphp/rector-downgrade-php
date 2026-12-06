<?php

namespace Rector\Tests\DowngradePhp80\Rector\FuncCall\DowngradeNumberFormatNoFourthArgRector\Fixture;

final class SkipFirstClassCallable
{
    public function run()
    {
        $callback = number_format(...);
    }
}
