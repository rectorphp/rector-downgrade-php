<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

final class ReturnMethodCallOnMatch
{
    public function run($value, $first, $second)
    {
        return (match ($value) {
            1 => $first,
            default => $second,
        })->run();
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

final class ReturnMethodCallOnMatch
{
    public function run($value, $first, $second)
    {
        switch ($value) {
            case 1:
                return ($first)->run();
            default:
                return ($second)->run();
        }
    }
}

?>
