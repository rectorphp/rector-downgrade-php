<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

final class MethodCall
{
    public function run()
    {
        $callback = $this->format(?, 2);
        $static = self::create('a', ?);
    }

    public function format(string $value, int $decimals): string
    {
        return $value;
    }

    public static function create(string $name, int $age): self
    {
        return new self();
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

final class MethodCall
{
    public function run()
    {
        $callback = (fn($value) => $this->format($value, 2));
        $static = (fn($age) => self::create('a', $age));
    }

    public function format(string $value, int $decimals): string
    {
        return $value;
    }

    public static function create(string $name, int $age): self
    {
        return new self();
    }
}

?>
