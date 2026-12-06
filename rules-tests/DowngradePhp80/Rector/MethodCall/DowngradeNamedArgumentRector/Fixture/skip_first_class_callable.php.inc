<?php

namespace Rector\Tests\DowngradePhp80\Rector\MethodCall\DowngradeNamedArgumentRector\Fixture;

final class SkipFirstClassCallable
{
    public function run()
    {
        $callback = $this->execute(...);
    }

    private function execute(string $name = "", int $count = 0)
    {
    }
}
